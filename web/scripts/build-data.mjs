import fs from "node:fs";
import path from "node:path";
import { fileURLToPath } from "node:url";

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const WEB_DIR = path.resolve(__dirname, "..");
const REPO_ROOT = path.resolve(WEB_DIR, "..");
const README_PATH = path.join(REPO_ROOT, "README.md");
const OUT_DIR = path.join(WEB_DIR, "src", "data");
const SOLUTIONS_DIR = path.join(OUT_DIR, "solutions");

function slugify(str) {
  return str
    .toLowerCase()
    .replace(/[^a-z0-9]+/g, "-")
    .replace(/^-+|-+$/g, "");
}

function parseHeader(code) {
  const lines = code.replace(/\r\n/g, "\n").split("\n");
  const meta = {
    approach: "",
    tc: "",
    sc: "",
  };
  let headerLines = 0;
  for (let i = 0; i < Math.min(lines.length, 10); i++) {
    const line = lines[i].trim();
    if (line.startsWith("// Problem:")) {
      headerLines = i + 1;
    } else if (line.startsWith("// Problem Link:")) {
      headerLines = i + 1;
    } else if (line.startsWith("// Approach:")) {
      meta.approach = line.slice("// Approach:".length).trim();
      headerLines = i + 1;
    } else if (line.startsWith("// TC:")) {
      meta.tc = line.slice("// TC:".length).trim();
      headerLines = i + 1;
    } else if (line.startsWith("// SC:")) {
      meta.sc = line.slice("// SC:".length).trim();
      headerLines = i + 1;
    } else if (line === "" && headerLines > 0) {
      headerLines = i + 1;
      break;
    } else if (headerLines > 0) {
      break;
    }
  }
  const body = headerLines > 0 ? lines.slice(headerLines).join("\n").trimStart() : lines.join("\n");
  return { meta, code: lines.join("\n"), body };
}

function parseReadme(md) {
  const lines = md.replace(/\r\n/g, "\n").split("\n");
  const sections = [];
  const problems = [];

  // Parse Problem Index section
  const idxStart = lines.findIndex((l) => l.trim() === "## Problem Index");
  if (idxStart === -1) {
    throw new Error("Could not find '## Problem Index' in README.md");
  }

  let currentSection = null;
  let currentFolder = "";

  for (let i = idxStart + 1; i < lines.length; i++) {
    const raw = lines[i].trim();
    if (raw.startsWith("## ") && raw !== "## Problem Index") break;

    if (raw.startsWith("### ")) {
      const name = raw.slice(4).trim();
      currentSection = {
        name,
        slug: slugify(name),
        folder: "",
        total: 0,
        completed: 0,
        index: sections.length + 1,
      };
      sections.push(currentSection);
      continue;
    }

    if (currentSection && raw.startsWith("Completed:")) {
      const mFolder = raw.match(/Folder:\s*\[`([^`]+)\/`\]/);
      if (mFolder) {
        currentFolder = mFolder[1];
        currentSection.folder = currentFolder;
      }
      continue;
    }

    if (currentSection && raw.startsWith("|") && !raw.startsWith("| #") && !raw.startsWith("|---")) {
      const cols = raw.split("|").map((c) => c.trim()).filter(Boolean);
      if (cols.length < 5) continue;

      const order = Number.parseInt(cols[0], 10);
      const id = Number.parseInt(cols[1], 10);
      if (Number.isNaN(id)) continue;

      const mTitle = cols[2].match(/^\[([^\]]+)\]\((https?:\/\/[^)]+)\)$/);
      const title = mTitle ? mTitle[1] : cols[2];
      const csesUrl = mTitle ? mTitle[2] : `https://cses.fi/problemset/task/${id}`;

      const mSol = cols[3].match(/\[`([^`]+)`\]\(\.\/([^)]+)\)/);
      const file = mSol ? mSol[1] : "";
      const relEncoded = mSol ? mSol[2] : "";
      const relPath = relEncoded ? decodeURIComponent(relEncoded) : `${currentFolder}/${file}`;

      const status = cols[4];

      currentSection.total += 1;
      if (status.toLowerCase() !== "missing") currentSection.completed += 1;

      problems.push({
        id,
        order,
        globalOrder: problems.length + 1,
        title,
        section: currentSection.name,
        sectionSlug: currentSection.slug,
        folder: currentFolder,
        file,
        relPath,
        csesUrl,
        status,
      });
    }
  }

  // Parse audit fixes table
  const fixes = [];
  const auditStart = lines.findIndex((l) => l.trim() === "## Existing File Audit & Fixes");
  if (auditStart !== -1) {
    for (let i = auditStart + 1; i < lines.length; i++) {
      const raw = lines[i].trim();
      if (raw.startsWith("## ") || raw.startsWith("Minor notes")) break;
      if (raw.startsWith("|") && !raw.startsWith("| Problem") && !raw.startsWith("|---")) {
        const cols = raw.split("|").map((c) => c.trim()).filter(Boolean);
        if (cols.length >= 3) {
          const mFile = cols[1].match(/\[`([^`]+)`\]/);
          const filePath = mFile ? mFile[1] : cols[1];
          const match = problems.find((p) => p.relPath === filePath);
          fixes.push({
            problem: cols[0],
            file: filePath,
            issue: cols[2].replace(/`/g, ""),
            id: match ? match.id : null,
          });
        }
      }
    }
  }

  return { sections, problems, fixes };
}

function main() {
  if (!fs.existsSync(README_PATH)) {
    throw new Error(`README.md not found at ${README_PATH}`);
  }

  fs.mkdirSync(SOLUTIONS_DIR, { recursive: true });

  const readme = fs.readFileSync(README_PATH, "utf8");
  const { sections, problems, fixes } = parseReadme(readme);

  let totalLines = 0;
  let totalBytes = 0;
  let existingCount = 0;
  let fixedCount = 0;
  let interactiveCount = 0;

  const enrichedProblems = problems.map((p) => {
    const absPath = path.join(REPO_ROOT, p.relPath);
    if (!fs.existsSync(absPath)) {
      throw new Error(`Missing solution file: ${absPath}`);
    }
    const rawCode = fs.readFileSync(absPath, "utf8");
    const { meta, code, body } = parseHeader(rawCode);
    const lineCount = code.split("\n").length;
    const byteCount = Buffer.byteLength(code, "utf8");

    totalLines += lineCount;
    totalBytes += byteCount;
    if (p.status.startsWith("Existing")) existingCount += 1;
    if (p.status.startsWith("Fixed")) fixedCount += 1;
    if (p.status.includes("Interactive")) interactiveCount += 1;

    const fullEntry = {
      ...p,
      approach: meta.approach,
      tc: meta.tc,
      sc: meta.sc,
      lines: lineCount,
      bytes: byteCount,
      code,
      body,
    };

    fs.writeFileSync(path.join(SOLUTIONS_DIR, `${p.id}.json`), JSON.stringify(fullEntry));

    return {
      id: p.id,
      order: p.order,
      globalOrder: p.globalOrder,
      title: p.title,
      section: p.section,
      sectionSlug: p.sectionSlug,
      folder: p.folder,
      file: p.file,
      relPath: p.relPath,
      csesUrl: p.csesUrl,
      status: p.status,
      approach: meta.approach,
      tc: meta.tc,
      sc: meta.sc,
      lines: lineCount,
      bytes: byteCount,
    };
  });

  // Curated showcase algorithms
  const featuredIds = [
    { id: 2134, tag: "Tree Decomposition", label: "Heavy-Light Decomposition" },
    { id: 2108, tag: "String Structure", label: "Suffix Automaton" },
    { id: 3429, tag: "Computational Geometry", label: "Li Chao Segment Tree" },
    { id: 3227, tag: "Sliding Window", label: "Slope & Ramp Hull" },
    { id: 2121, tag: "Network Flow", label: "Min-Cost Max-Flow" },
  ];

  const featured = featuredIds
    .map((item) => {
      const p = enrichedProblems.find((x) => x.id === item.id);
      if (!p) return null;
      const full = JSON.parse(fs.readFileSync(path.join(SOLUTIONS_DIR, `${item.id}.json`), "utf8"));
      // Short preview snippet (up to 28 meaningful lines)
      const snippet = full.body.split("\n").slice(0, 28).join("\n");
      return {
        ...item,
        title: p.title,
        section: p.section,
        sectionSlug: p.sectionSlug,
        tc: p.tc,
        sc: p.sc,
        approach: p.approach,
        lines: p.lines,
        snippet,
      };
    })
    .filter(Boolean);

  const catalog = {
    stats: {
      total: enrichedProblems.length,
      completed: enrichedProblems.filter((p) => p.status.toLowerCase() !== "missing").length,
      sections: sections.length,
      totalLines,
      totalBytes,
      existingCount,
      fixedCount,
      newCount: enrichedProblems.length - existingCount - fixedCount,
      interactiveCount,
    },
    sections,
    problems: enrichedProblems,
    featured,
    fixes,
    generatedAt: new Date().toISOString(),
  };

  fs.writeFileSync(path.join(OUT_DIR, "catalog.json"), JSON.stringify(catalog));
  console.log(
    `Built CSES web data: ${enrichedProblems.length} problems across ${sections.length} sections (${totalLines.toLocaleString()} lines of C++17).`
  );
}

main();
