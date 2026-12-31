import Link from "next/link";
import { notFound } from "next/navigation";
import { ArrowLeft, ArrowRight, ArrowUpRight, FileCode2 } from "lucide-react";
import { getCatalog, getProblemDetail } from "@/lib/data";
import { Navbar } from "@/components/Navbar";
import { Footer } from "@/components/Footer";
import { CodeBlock } from "@/components/CodeBlock";
import {
  ScrollProgressBar,
  SectionReveal,
} from "@/components/MotionPrimitives";

export function generateStaticParams() {
  const catalog = getCatalog();
  return catalog.problems.map((p) => ({ id: String(p.id) }));
}

export async function generateMetadata({
  params,
}: {
  params: Promise<{ id: string }>;
}) {
  const { id } = await params;
  const detail = getProblemDetail(Number(id));
  if (!detail) return { title: "Not Found - CSES 400" };
  return {
    title: `${detail.title} (#${detail.id}) - CSES 400`,
    description:
      detail.approach ||
      `C++17 solution for CSES ${detail.title} (${detail.section}).`,
  };
}

export default async function ProblemPage({
  params,
}: {
  params: Promise<{ id: string }>;
}) {
  const { id } = await params;
  const numId = Number(id);
  const catalog = getCatalog();
  const detail = getProblemDetail(numId);
  if (!detail) notFound();

  const idx = catalog.problems.findIndex((p) => p.id === numId);
  const prev = idx > 0 ? catalog.problems[idx - 1] : null;
  const next =
    idx < catalog.problems.length - 1 ? catalog.problems[idx + 1] : null;
  const isFixed = detail.status.startsWith("Fixed");

  return (
    <div className="min-h-screen flex flex-col">
      <ScrollProgressBar />
      <Navbar minimal />

      <main className="flex-1 max-w-5xl w-full mx-auto px-6 md:px-10 py-10 md:py-14">
        <SectionReveal y={14}>
          {/* Breadcrumbs */}
          <div
            className="flex flex-wrap items-center gap-2 text-[12.5px] font-mono mb-8"
            style={{ color: "var(--fg-subtle)" }}
          >
            <Link
              href="/"
              className="hover:opacity-100 opacity-75 transition-opacity"
            >
              Home
            </Link>
            <span>/</span>
            <Link
              href={`/sections/${detail.sectionSlug}`}
              className="hover:opacity-100 opacity-75 transition-opacity"
            >
              {detail.section}
            </Link>
            <span>/</span>
            <span style={{ color: "var(--fg)" }}>#{detail.id}</span>
          </div>

          {/* Title & actions */}
          <div
            className="flex flex-col md:flex-row md:items-end justify-between gap-6 pb-8 border-b"
            style={{ borderColor: "var(--border)" }}
          >
            <div>
              <div className="flex flex-wrap items-center gap-2.5 mb-3">
                <span
                  className="inline-flex items-center gap-1.5 text-[11px] font-mono px-2.5 py-0.5 rounded-full"
                  style={{
                    backgroundColor: isFixed
                      ? "var(--amber-soft)"
                      : "var(--bg-subtle)",
                    color: isFixed ? "var(--amber)" : "var(--fg-muted)",
                  }}
                >
                  <span
                    className="w-1.5 h-1.5 rounded-full"
                    style={{
                      backgroundColor: isFixed
                        ? "var(--amber)"
                        : "var(--emerald)",
                    }}
                  />
                  {detail.status}
                </span>
                <span
                  className="font-mono text-[11.5px]"
                  style={{ color: "var(--fg-subtle)" }}
                >
                  {detail.lines} lines · {(detail.bytes / 1024).toFixed(1)} KB
                </span>
              </div>
              <h1 className="text-3xl md:text-4xl font-semibold tracking-[-0.03em]">
                {detail.title}
              </h1>
              <p
                className="mt-2 inline-flex items-center gap-1.5 font-mono text-[12px]"
                style={{ color: "var(--fg-subtle)" }}
              >
                <FileCode2 className="w-3.5 h-3.5" />
                {detail.relPath}
              </p>
            </div>

            <a
              href={detail.csesUrl}
              target="_blank"
              rel="noopener noreferrer"
              className="inline-flex items-center gap-1.5 self-start md:self-auto px-4 py-2 rounded-full border text-[13px] font-mono transition-colors hover:bg-[var(--bg-subtle)]"
              style={{
                borderColor: "var(--border-strong)",
                color: "var(--fg)",
              }}
            >
              Open on CSES
              <ArrowUpRight className="w-3.5 h-3.5" />
            </a>
          </div>
        </SectionReveal>

        {/* Metadata cards */}
        <SectionReveal
          delay={0.08}
          className="grid grid-cols-1 md:grid-cols-12 gap-4 my-8"
        >
          <div
            className="md:col-span-6 rounded-xl border p-5"
            style={{
              borderColor: "var(--border)",
              backgroundColor: "var(--bg-elevated)",
            }}
          >
            <div
              className="font-mono text-[10.5px] uppercase tracking-[0.14em]"
              style={{ color: "var(--fg-subtle)" }}
            >
              Approach
            </div>
            <p
              className="mt-2 text-[14px] leading-relaxed"
              style={{ color: "var(--fg-muted)" }}
            >
              {detail.approach ||
                "Preserved pre-existing solution from the repository (see C++ source below)."}
            </p>
          </div>
          <div
            className="md:col-span-3 rounded-xl border p-5"
            style={{
              borderColor: "var(--border)",
              backgroundColor: "var(--bg-elevated)",
            }}
          >
            <div
              className="font-mono text-[10.5px] uppercase tracking-[0.14em]"
              style={{ color: "var(--fg-subtle)" }}
            >
              Time Complexity
            </div>
            <div className="mt-2 font-mono text-[13.5px] font-medium">
              {detail.tc || "See source"}
            </div>
          </div>
          <div
            className="md:col-span-3 rounded-xl border p-5"
            style={{
              borderColor: "var(--border)",
              backgroundColor: "var(--bg-elevated)",
            }}
          >
            <div
              className="font-mono text-[10.5px] uppercase tracking-[0.14em]"
              style={{ color: "var(--fg-subtle)" }}
            >
              Space Complexity
            </div>
            <div className="mt-2 font-mono text-[13.5px] font-medium">
              {detail.sc || "See source"}
            </div>
          </div>
        </SectionReveal>

        {/* Full syntax-highlighted code */}
        <SectionReveal delay={0.14}>
          <CodeBlock code={detail.code} filename={detail.file} downloadable />
        </SectionReveal>

        {/* Prev / Next navigation */}
        <SectionReveal
          delay={0.18}
          className="grid grid-cols-1 sm:grid-cols-2 gap-4 mt-10"
        >
          {prev ? (
            <Link
              href={`/problems/${prev.id}`}
              className="group rounded-xl border p-4 flex items-center gap-3 transition-colors hover:bg-[var(--bg-subtle)]"
              style={{
                borderColor: "var(--border)",
                backgroundColor: "var(--bg-elevated)",
              }}
            >
              <ArrowLeft
                className="w-4 h-4 shrink-0 transition-transform group-hover:-translate-x-0.5"
                style={{ color: "var(--fg-subtle)" }}
              />
              <div className="min-w-0">
                <div
                  className="font-mono text-[11px]"
                  style={{ color: "var(--fg-subtle)" }}
                >
                  Previous · #{prev.id}
                </div>
                <div className="text-[14px] font-medium truncate">
                  {prev.title}
                </div>
              </div>
            </Link>
          ) : (
            <div />
          )}

          {next ? (
            <Link
              href={`/problems/${next.id}`}
              className="group rounded-xl border p-4 flex items-center justify-end gap-3 text-right transition-colors hover:bg-[var(--bg-subtle)]"
              style={{
                borderColor: "var(--border)",
                backgroundColor: "var(--bg-elevated)",
              }}
            >
              <div className="min-w-0">
                <div
                  className="font-mono text-[11px]"
                  style={{ color: "var(--fg-subtle)" }}
                >
                  Next · #{next.id}
                </div>
                <div className="text-[14px] font-medium truncate">
                  {next.title}
                </div>
              </div>
              <ArrowRight
                className="w-4 h-4 shrink-0 transition-transform group-hover:translate-x-0.5"
                style={{ color: "var(--fg-subtle)" }}
              />
            </Link>
          ) : (
            <div />
          )}
        </SectionReveal>
      </main>

      <Footer />
    </div>
  );
}
