"use client";

import Link from "next/link";
import { motion } from "framer-motion";
import { ArrowDownRight, ArrowRight, Terminal } from "lucide-react";
import type { CatalogData } from "@/lib/types";
import { EASE_OUT_EXPO, ParallaxShift } from "./MotionPrimitives";
import { VisitorCounter } from "./VisitorCounter";

export function HeroSection({ stats }: { stats: CatalogData["stats"] }) {
  return (
    <section className="relative overflow-hidden">
      {/* Subtle fading dot grid */}
      <div
        aria-hidden="true"
        className="absolute inset-0 dot-grid pointer-events-none"
        style={{
          maskImage:
            "radial-gradient(ellipse 75% 65% at 50% 25%, black 20%, transparent 100%)",
          WebkitMaskImage:
            "radial-gradient(ellipse 75% 65% at 50% 25%, black 20%, transparent 100%)",
        }}
      />

      <div className="relative max-w-6xl mx-auto px-6 md:px-10 pt-10 pb-16 md:pt-14 md:pb-20">
        <VisitorCounter />
        <div className="grid grid-cols-1 lg:grid-cols-12 gap-12 items-center">
          {/* Left column: CP-first headline */}
          <div className="lg:col-span-7">
            <motion.div
              initial={{ opacity: 0, y: 14 }}
              animate={{ opacity: 1, y: 0 }}
              transition={{ duration: 0.55, ease: EASE_OUT_EXPO }}
              className="inline-flex items-center gap-2.5 px-3 py-1 rounded-full border text-[12px] font-mono mb-8"
              style={{
                borderColor: "var(--border)",
                backgroundColor: "var(--bg-elevated)",
                color: "var(--fg-muted)",
              }}
            >
              <span
                className="w-1.5 h-1.5 rounded-full animate-pulse"
                style={{ backgroundColor: "var(--emerald)" }}
              />
              CSES Problem Set · {stats.completed}/{stats.total} · C++17
            </motion.div>

            <div className="overflow-hidden">
              <motion.h1
                initial={{ y: "100%", opacity: 0 }}
                animate={{ y: 0, opacity: 1 }}
                transition={{
                  duration: 0.78,
                  delay: 0.08,
                  ease: EASE_OUT_EXPO,
                }}
                className="text-4xl sm:text-5xl md:text-6xl font-semibold tracking-[-0.04em] leading-[1.06]"
              >
                Built for AC.
              </motion.h1>
            </div>
            <div className="overflow-hidden">
              <motion.h1
                initial={{ y: "100%", opacity: 0 }}
                animate={{ y: 0, opacity: 1 }}
                transition={{
                  duration: 0.78,
                  delay: 0.16,
                  ease: EASE_OUT_EXPO,
                }}
                className="text-4xl sm:text-5xl md:text-6xl font-semibold tracking-[-0.04em] leading-[1.06]"
                style={{ color: "var(--fg-subtle)" }}
              >
                Engineered for 1.00s.
              </motion.h1>
            </div>

            <motion.p
              initial={{ opacity: 0, y: 16 }}
              animate={{ opacity: 1, y: 0 }}
              transition={{ duration: 0.68, delay: 0.28, ease: EASE_OUT_EXPO }}
              className="mt-6 text-[16px] md:text-[17px] leading-relaxed max-w-xl"
              style={{ color: "var(--fg-muted)" }}
            >
              Complete C++17 reference archive for competitive programmers
              covering all {stats.total} CSES problems across {stats.sections}{" "}
              categories - clean code, optimal asymptotics, exact{" "}
              <span className="font-mono text-[14.5px]">TC / SC</span> bounds,
              and zero fluff.
            </motion.p>

            <motion.div
              initial={{ opacity: 0, y: 16 }}
              animate={{ opacity: 1, y: 0 }}
              transition={{ duration: 0.65, delay: 0.38, ease: EASE_OUT_EXPO }}
              className="mt-9 flex flex-wrap items-center gap-3"
            >
              <a
                href="#archive"
                className="inline-flex items-center gap-2 px-5 py-2.5 rounded-full text-[14px] font-medium transition-opacity hover:opacity-85"
                style={{
                  backgroundColor: "var(--fg)",
                  color: "var(--bg)",
                }}
              >
                Browse all 400 problems
                <ArrowRight className="w-4 h-4" />
              </a>
              <a
                href="#sections"
                className="inline-flex items-center gap-2 px-5 py-2.5 rounded-full border text-[14px] font-medium transition-colors hover:bg-[var(--bg-subtle)]"
                style={{
                  borderColor: "var(--border-strong)",
                  color: "var(--fg)",
                }}
              >
                Jump to sections
                <ArrowDownRight className="w-4 h-4" />
              </a>
            </motion.div>

            {/* Micro CP craft chips */}
            <motion.div
              initial={{ opacity: 0 }}
              animate={{ opacity: 1 }}
              transition={{ duration: 0.6, delay: 0.5, ease: EASE_OUT_EXPO }}
              className="mt-8 flex flex-wrap items-center gap-x-5 gap-y-2 text-[12px] font-mono"
              style={{ color: "var(--fg-subtle)" }}
            >
              <span>fast I/O</span>
              <span>·</span>
              <span>iterative trees</span>
              <span>·</span>
              <span>__int128 geometry</span>
              <span>·</span>
              <span>anti-hash safe</span>
            </motion.div>
          </div>

          {/* Right column: minimalist contest-grade snapshot card */}
          <div className="lg:col-span-5">
            <ParallaxShift offset={20}>
              <motion.div
                initial={{ opacity: 0, y: 24, scale: 0.98 }}
                animate={{ opacity: 1, y: 0, scale: 1 }}
                transition={{ duration: 0.8, delay: 0.22, ease: EASE_OUT_EXPO }}
                className="rounded-2xl border p-6 shadow-[0_1px_2px_rgba(0,0,0,0.03)]"
                style={{
                  borderColor: "var(--border)",
                  backgroundColor: "var(--bg-elevated)",
                }}
              >
                <div
                  className="flex items-center justify-between pb-4 border-b font-mono text-[11px] uppercase tracking-[0.14em]"
                  style={{
                    borderColor: "var(--border)",
                    color: "var(--fg-subtle)",
                  }}
                >
                  <span className="inline-flex items-center gap-1.5">
                    <Terminal className="w-3.5 h-3.5" />
                    Archive Telemetry
                  </span>
                  <span style={{ color: "var(--emerald)" }}>AC Ready</span>
                </div>

                <div className="grid grid-cols-2 gap-y-6 gap-x-4 py-6">
                  {[
                    {
                      value: `${stats.completed}/${stats.total}`,
                      label: "CSES problems solved",
                    },
                    {
                      value: String(stats.sections),
                      label: "Official categories",
                    },
                    {
                      value: stats.totalLines.toLocaleString(),
                      label: "Lines of C++17",
                    },
                    { value: "O(opt)", label: "Tight time/space bounds" },
                  ].map((stat, idx) => (
                    <motion.div
                      key={stat.label}
                      initial={{ opacity: 0, y: 12 }}
                      animate={{ opacity: 1, y: 0 }}
                      transition={{
                        duration: 0.5,
                        delay: 0.36 + idx * 0.06,
                        ease: EASE_OUT_EXPO,
                      }}
                    >
                      <div className="text-2xl md:text-3xl font-semibold tracking-[-0.03em] tabular-nums">
                        {stat.value}
                      </div>
                      <div
                        className="mt-1 text-[12.5px]"
                        style={{ color: "var(--fg-muted)" }}
                      >
                        {stat.label}
                      </div>
                    </motion.div>
                  ))}
                </div>

                <div
                  className="pt-4 border-t"
                  style={{ borderColor: "var(--border)" }}
                >
                  <div
                    className="flex items-center justify-between text-[11.5px] font-mono mb-2"
                    style={{ color: "var(--fg-muted)" }}
                  >
                    <span>Problemset Coverage</span>
                    <span className="tabular-nums">100.0%</span>
                  </div>
                  <div
                    className="h-1.5 rounded-full overflow-hidden"
                    style={{ backgroundColor: "var(--bg-subtle)" }}
                  >
                    <motion.div
                      className="h-full origin-left rounded-full"
                      style={{ backgroundColor: "var(--fg)" }}
                      initial={{ scaleX: 0 }}
                      animate={{ scaleX: 1 }}
                      transition={{
                        duration: 1.1,
                        delay: 0.45,
                        ease: EASE_OUT_EXPO,
                      }}
                    />
                  </div>
                  <div className="mt-4 flex items-center justify-between gap-2 text-[12px] font-mono">
                    <Link
                      href="/problems/2134"
                      className="opacity-70 hover:opacity-100 transition-opacity truncate"
                    >
                      Path Queries II (#2134) →
                    </Link>
                    <a
                      href="https://leetsets.vercel.app/"
                      target="_blank"
                      rel="noopener noreferrer"
                      className="shrink-0 opacity-60 hover:opacity-100 transition-opacity"
                      style={{ color: "var(--emerald)" }}
                    >
                      LeetSets ↗
                    </a>
                  </div>
                </div>
              </motion.div>
            </ParallaxShift>
          </div>
        </div>
      </div>
    </section>
  );
}
