"use client";

import { useState } from "react";
import Link from "next/link";
import { AnimatePresence, motion } from "framer-motion";
import { ArrowUpRight } from "lucide-react";
import type { FeaturedAlgo } from "@/lib/types";
import { CodeBlock } from "./CodeBlock";
import { EASE_OUT_EXPO, SectionReveal } from "./MotionPrimitives";

export function FeaturedAlgorithms({ items }: { items: FeaturedAlgo[] }) {
  const [activeIdx, setActiveIdx] = useState(0);
  const active = items[activeIdx];

  return (
    <section id="featured" className="max-w-6xl mx-auto px-6 md:px-10 py-8 md:py-12">
      <SectionReveal className="flex flex-col md:flex-row md:items-end justify-between gap-6 mb-10">
        <div>
          <h2 className="text-3xl md:text-4xl font-semibold tracking-[-0.03em]">
            Patterns that survive contest day.
          </h2>
          <p className="mt-3 text-[15px] max-w-xl leading-relaxed" style={{ color: "var(--fg-muted)" }}>
            Clean, iterative, overflow-safe C++17 implementations designed to pass strict
            time and memory limits without fragile hacks.
          </p>
        </div>
        <span className="font-mono text-[12px]" style={{ color: "var(--fg-subtle)" }}>
          g++ -std=c++17 -O2 -Wall -Wextra
        </span>
      </SectionReveal>

      {/* Animated tab selector */}
      <SectionReveal delay={0.08}>
        <div
          className="flex flex-wrap gap-2 pb-6 border-b mb-8"
          style={{ borderColor: "var(--border)" }}
        >
          {items.map((item, idx) => {
            const isActive = idx === activeIdx;
            return (
              <button
                key={item.id}
                type="button"
                onClick={() => setActiveIdx(idx)}
                className="relative px-3.5 py-2 rounded-full text-[13px] transition-colors cursor-pointer"
                style={{
                  color: isActive ? "var(--bg)" : "var(--fg-muted)",
                }}
              >
                {isActive && (
                  <motion.span
                    layoutId="featured-pill"
                    transition={{ type: "spring", stiffness: 360, damping: 32 }}
                    className="absolute inset-0 rounded-full"
                    style={{ backgroundColor: "var(--fg)" }}
                  />
                )}
                <span className="relative z-10 font-medium">{item.label}</span>
              </button>
            );
          })}
        </div>
      </SectionReveal>

      {/* Tab content */}
      <AnimatePresence mode="wait">
        <motion.div
          key={active.id}
          initial={{ opacity: 0, y: 14 }}
          animate={{ opacity: 1, y: 0 }}
          exit={{ opacity: 0, y: -10 }}
          transition={{ duration: 0.38, ease: EASE_OUT_EXPO }}
          className="grid grid-cols-1 lg:grid-cols-12 gap-8 items-start"
        >
          <div className="lg:col-span-5 flex flex-col justify-between gap-6">
            <div>
              <div className="flex items-center gap-2 font-mono text-[11px] uppercase tracking-[0.14em]" style={{ color: "var(--fg-subtle)" }}>
                <span>{active.tag}</span>
                <span>·</span>
                <span>#{active.id}</span>
              </div>
              <h3 className="mt-3 text-2xl font-semibold tracking-[-0.02em]">
                {active.title}
              </h3>
              <p className="mt-3 text-[14.5px] leading-relaxed" style={{ color: "var(--fg-muted)" }}>
                {active.approach}
              </p>
            </div>

            <div className="grid grid-cols-2 gap-3">
              <div
                className="rounded-xl border p-4"
                style={{
                  borderColor: "var(--border)",
                  backgroundColor: "var(--bg-elevated)",
                }}
              >
                <div className="font-mono text-[10px] uppercase tracking-[0.14em]" style={{ color: "var(--fg-subtle)" }}>
                  Time Complexity
                </div>
                <div className="mt-1.5 font-mono text-[13px] font-medium">
                  {active.tc || "—"}
                </div>
              </div>
              <div
                className="rounded-xl border p-4"
                style={{
                  borderColor: "var(--border)",
                  backgroundColor: "var(--bg-elevated)",
                }}
              >
                <div className="font-mono text-[10px] uppercase tracking-[0.14em]" style={{ color: "var(--fg-subtle)" }}>
                  Space Complexity
                </div>
                <div className="mt-1.5 font-mono text-[13px] font-medium">
                  {active.sc || "—"}
                </div>
              </div>
            </div>

            <div className="flex items-center gap-4">
              <Link
                href={`/problems/${active.id}`}
                className="inline-flex items-center gap-1.5 text-[13.5px] font-medium px-4 py-2.5 rounded-full transition-opacity hover:opacity-85"
                style={{
                  backgroundColor: "var(--fg)",
                  color: "var(--bg)",
                }}
              >
                Read full solution
                <ArrowUpRight className="w-4 h-4" />
              </Link>
              <span className="font-mono text-[12px] tabular-nums" style={{ color: "var(--fg-subtle)" }}>
                {active.lines} lines
              </span>
            </div>
          </div>

          <div className="lg:col-span-7">
            <CodeBlock
              code={active.snippet}
              filename={`${active.title}.cpp`}
              maxHeight="390px"
            />
          </div>
        </motion.div>
      </AnimatePresence>
    </section>
  );
}
