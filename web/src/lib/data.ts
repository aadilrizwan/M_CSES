import fs from "node:fs";
import path from "node:path";
import type { CatalogData, ProblemDetail } from "./types";

const DATA_DIR = path.join(process.cwd(), "src", "data");

let cachedCatalog: CatalogData | null = null;

export function getCatalog(): CatalogData {
  if (!cachedCatalog) {
    const raw = fs.readFileSync(path.join(DATA_DIR, "catalog.json"), "utf8");
    cachedCatalog = JSON.parse(raw) as CatalogData;
  }
  return cachedCatalog;
}

export function getProblemDetail(id: number): ProblemDetail | null {
  const filePath = path.join(DATA_DIR, "solutions", `${id}.json`);
  if (!fs.existsSync(filePath)) return null;
  const raw = fs.readFileSync(filePath, "utf8");
  return JSON.parse(raw) as ProblemDetail;
}
