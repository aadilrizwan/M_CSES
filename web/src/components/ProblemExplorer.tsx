"use client";

import { useMemo, useState } from "react";
import Link from "next/link";
import { motion } from "framer-motion";
import { ArrowUpRight, Search, X } from "lucide-react";
import type { ProblemSummary, SectionInfo } from "@/lib/types";
import { EASE_OUT_EXPO, SectionReveal } from "./MotionPrimitives";

const PAGE_SIZE = 32;

const STATUS_FILTERS = [
  { key: "all", label: "All" },
  { key: "verified", label: "Verified" },
  { key: "fixed", label: "Fixed" },
  { key: "existing", label: "Existing" },
  { key: "interactive", label: "Interactive" },
] as const;

type StatusKey = (typeof STATUS_FILTERS)[number]["key"];

export function ProblemExplorer({
  problems,
  sections,
}: {
  problems: ProblemSummary[];
  sections: SectionInfo[];
}) {
  const [query, setQuery] = useState("");
  const [selectedSection, setSelectedSection] = useState("all");
  const [statusFilter, setStatusFilter] = useState<StatusKey>("all");
  const [visibleCount, setVisibleCount] = useState(PAGE_SIZE);

  const filtered = useMemo(() => {
    const q = query.trim().toLowerCase();
    return problems.filter((p) => {
      if (selectedSection !== "all" && p.sectionSlug !== selectedSection) return false;
      if (statusFilter === "fixed" && !p.status.startsWith("Fixed")) return false;
      if (statusFilter === "existing" && !p.status.startsWith("Existing")) return false;
      if (statusFilter === "interactive" && !p.status.includes("Interactive")) return false;
      if (statusFilter === "verified" && p.status !== "Verified") return false;
      if (!q) return true;
      return (
        p.title.toLowerCase().includes(q) ||
        String(p.id).includes(q) ||
        p.section.toLowerCase().includes(q) ||
        p.approach.toLowerCase().includes(q) ||
        p.tc.toLowerCase().includes(q)
      );
    });
  }, [problems, query, selectedSection, statusFilter]);

  const visible = filtered.slice(0, visibleCount);
  const hasMore = visibleCount < filtered.length;

  const resetFilters = () => {
    setQuery("");
    setSelectedSection("all");
    setStatusFilter("all");
    setVisibleCount(PAGE_SIZE);
  };

  return (
    <section id="archive" className="max-w-6xl mx-auto px-6 md:px-10 py-8 md:py-12">
      <SectionReveal className="flex flex-col md:flex-row md:items-end justify-between gap-4 mb-8">
        <div>
          <h2 className="text-3xl md:text-4xl font-semibold tracking-[-0.03em]">
            400 problems. Instant lookup.
          </h2>
          <p className="mt-3 text-[15px] max-w-xl leading-relaxed" style={{ color: "var(--fg-muted)" }}>
            Search by task ID, technique, complexity class, or category — jump straight into
            approach notes and copy-ready C++17.
          </p>
        </div>
        <span className="font-mono text-[12px] tabular-nums" style={{ color: "var(--fg-subtle)" }}>
          Showing {visible.length} of {filtered.length}
        </span>
      </SectionReveal>

      {/* Search & filter controls */}
      <SectionReveal delay={0.06} className="space-y-4 mb-8">
        <div className="flex flex-col sm:flex-row gap-3">
          <div className="relative flex-1">
            <Search
              className="w-4 h-4 absolute left-3.5 top-1/2 -translate-y-1/2 pointer-events-none"
              style={{ color: "var(--fg-subtle)" }}
            />
            <input
              type="text"
              value={query}
              onChange={(e) => {
                setQuery(e.target.value);
                setVisibleCount(PAGE_SIZE);
              }}
              placeholder="Search e.g. Dijkstra, 2134, segment tree, O(n log n)…"
              className="w-full pl-10 pr-9 py-2.5 rounded-xl border text-[14px] outline-none transition-colors"
              style={{
                borderColor: "var(--border)",
                backgroundColor: "var(--bg-elevated)",
                color: "var(--fg)",
              }}
            />
            {query && (
              <button
                type="button"
                onClick={() => setQuery("")}
                aria-label="Clear search"
                className="absolute right-3 top-1/2 -translate-y-1/2 cursor-pointer"
                style={{ color: "var(--fg-subtle)" }}
              >
                <X className="w-3.5 h-3.5" />
              </button>
            )}
          </div>

          <select
            value={selectedSection}
            onChange={(e) => {
              setSelectedSection(e.target.value);
              setVisibleCount(PAGE_SIZE);
            }}
            aria-label="Filter by CSES section"
            className="px-3.5 py-2.5 rounded-xl border text-[13.5px] outline-none cursor-pointer sm:w-64"
            style={{
              borderColor: "var(--border)",
              backgroundColor: "var(--bg-elevated)",
              color: "var(--fg)",
            }}
          >
            <option value="all">All 18 sections</option>
            {sections.map((s) => (
              <option key={s.slug} value={s.slug}>
                {s.name} ({s.total})
              </option>
            ))}
          </select>
        </div>

        <div className="flex flex-wrap items-center gap-2">
          {STATUS_FILTERS.map((f) => {
            const active = statusFilter === f.key;
            return (
              <button
                key={f.key}
                type="button"
                onClick={() => {
                  setStatusFilter(f.key);
                  setVisibleCount(PAGE_SIZE);
                }}
                className="px-3 py-1 rounded-full text-[12px] font-mono border transition-colors cursor-pointer"
                style={{
                  borderColor: active ? "var(--fg)" : "var(--border)",
                  backgroundColor: active ? "var(--fg)" : "transparent",
                  color: active ? "var(--bg)" : "var(--fg-muted)",
                }}
              >
                {f.label}
              </button>
            );
          })}
          {(query || selectedSection !== "all" || statusFilter !== "all") && (
            <button
              type="button"
              onClick={resetFilters}
              className="ml-1 text-[12px] font-mono underline underline-offset-4 cursor-pointer"
              style={{ color: "var(--fg-muted)" }}
            >
              Reset
            </button>
          )}
        </div>
      </SectionReveal>

      {/* Clean editorial index table */}
      <motion.div
        initial={{ opacity: 0, y: 16 }}
        whileInView={{ opacity: 1, y: 0 }}
        viewport={{ once: true, amount: "some" }}
        transition={{ duration: 0.6, ease: EASE_OUT_EXPO }}
        className="rounded-xl border overflow-hidden"
        style={{
          borderColor: "var(--border)",
          backgroundColor: "var(--bg-elevated)",
        }}
      >
        <div
          className="hidden md:grid grid-cols-12 gap-4 px-5 py-3 text-[11px] font-mono uppercase tracking-[0.12em] border-b"
          style={{
            borderColor: "var(--border)",
            color: "var(--fg-subtle)",
            backgroundColor: "var(--bg-subtle)",
          }}
        >
          <div className="col-span-1">ID</div>
          <div className="col-span-4">Problem</div>
          <div className="col-span-3">Section</div>
          <div className="col-span-2">Time</div>
          <div className="col-span-2 text-right">Status</div>
        </div>

        {visible.length === 0 ? (
          <div className="px-6 py-16 text-center">
            <p className="text-[14.5px]" style={{ color: "var(--fg-muted)" }}>
              No solutions match your filters.
            </p>
            <button
              type="button"
              onClick={resetFilters}
              className="mt-3 text-[13px] font-mono underline underline-offset-4 cursor-pointer"
              style={{ color: "var(--fg)" }}
            >
              Clear filters
            </button>
          </div>
        ) : (
          <div className="divide-y" style={{ borderColor: "var(--border)" }}>
            {visible.map((p) => {
              const isFixed = p.status.startsWith("Fixed");
              return (
                <Link
                  key={p.id}
                  href={`/problems/${p.id}`}
                  className="group grid grid-cols-1 md:grid-cols-12 gap-2 md:gap-4 px-5 py-3.5 items-center transition-colors duration-150 hover:bg-[var(--bg-subtle)]"
                  style={{ borderColor: "var(--border)" }}
                >
                  <div className="md:col-span-1 font-mono text-[12px] tabular-nums" style={{ color: "var(--fg-subtle)" }}>
                    {p.id}
                  </div>
                  <div className="md:col-span-4 flex items-center gap-2 min-w-0">
                    <span className="text-[14.5px] font-medium truncate">
                      {p.title}
                    </span>
                    <ArrowUpRight
                      className="w-3.5 h-3.5 shrink-0 opacity-0 -translate-x-1 transition-all duration-200 group-hover:opacity-70 group-hover:translate-x-0"
                      style={{ color: "var(--fg-muted)" }}
                    />
                  </div>
                  <div className="md:col-span-3 text-[13px] truncate" style={{ color: "var(--fg-muted)" }}>
                    {p.section}
                  </div>
                  <div className="md:col-span-2 font-mono text-[12px] truncate" style={{ color: "var(--fg-muted)" }}>
                    {p.tc || "—"}
                  </div>
                  <div className="md:col-span-2 flex md:justify-end">
                    <span
                      className="inline-flex items-center gap-1.5 text-[11px] font-mono px-2.5 py-0.5 rounded-full"
                      style={{
                        backgroundColor: isFixed ? "var(--amber-soft)" : "var(--bg-subtle)",
                        color: isFixed ? "var(--amber)" : "var(--fg-muted)",
                      }}
                    >
                      <span
                        className="w-1.5 h-1.5 rounded-full"
                        style={{
                          backgroundColor: isFixed ? "var(--amber)" : "var(--emerald)",
                        }}
                      />
                      {isFixed ? "Fixed" : p.status.includes("Interactive") ? "Interactive" : p.status.startsWith("Existing") ? "Existing" : "Verified"}
                    </span>
                  </div>
                </Link>
              );
            })}
          </div>
        )}
      </motion.div>

      {hasMore && (
        <div className="mt-6 flex justify-center">
          <button
            type="button"
            onClick={() => setVisibleCount((c) => c + PAGE_SIZE)}
            className="px-5 py-2.5 rounded-full border text-[13px] font-medium transition-colors cursor-pointer hover:bg-[var(--bg-subtle)]"
            style={{
              borderColor: "var(--border-strong)",
              color: "var(--fg)",
            }}
          >
            Load {Math.min(PAGE_SIZE, filtered.length - visibleCount)} more ({filtered.length - visibleCount} remaining)
          </button>
        </div>
      )}
    </section>
  );
}
