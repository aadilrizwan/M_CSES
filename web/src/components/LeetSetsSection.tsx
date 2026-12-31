"use client";

import { motion } from "framer-motion";
import { ArrowUpRight, BriefcaseBusiness, CalendarClock, Layers } from "lucide-react";
import { EASE_OUT_EXPO, SectionReveal, StaggerGrid, StaggerItem } from "./MotionPrimitives";

const WINDOWS = [
  { label: "30 Days", detail: "Last-minute OA sprint" },
  { label: "3 Months", detail: "Active interview loop" },
  { label: "6 Months", detail: "Deep pattern mastery" },
  { label: "All-Time", detail: "Full company frequency bank" },
];

export function LeetSetsSection() {
  return (
    <section id="leetsets" className="max-w-6xl mx-auto px-6 md:px-10 py-8 md:py-16">
      <SectionReveal>
        <div
          className="relative overflow-hidden rounded-2xl border p-8 md:p-12"
          style={{
            borderColor: "var(--border-strong)",
            backgroundColor: "var(--bg-elevated)",
          }}
        >
          {/* Subtle corner dot texture */}
          <div
            aria-hidden="true"
            className="absolute inset-0 dot-grid opacity-60 pointer-events-none"
            style={{
              maskImage: "radial-gradient(ellipse 60% 70% at 88% 20%, black 10%, transparent 75%)",
              WebkitMaskImage: "radial-gradient(ellipse 60% 70% at 88% 20%, black 10%, transparent 75%)",
            }}
          />

          <div className="relative grid grid-cols-1 lg:grid-cols-12 gap-10 items-center">
            {/* Left: pitch tailored to CP-ers doing OAs & interviews */}
            <div className="lg:col-span-7">
              <div
                className="inline-flex items-center gap-2 px-3 py-1 rounded-full border text-[11px] font-mono uppercase tracking-[0.14em] mb-6"
                style={{
                  borderColor: "var(--border)",
                  backgroundColor: "var(--bg-subtle)",
                  color: "var(--fg-muted)",
                }}
              >
                <span
                  className="w-1.5 h-1.5 rounded-full"
                  style={{ backgroundColor: "var(--emerald)" }}
                />
                Companion Project · LeetSets
              </div>

              <h2 className="text-3xl md:text-4xl font-semibold tracking-[-0.03em] leading-[1.12]">
                Done grinding CSES?
                <br />
                <span style={{ color: "var(--fg-subtle)" }}>Now clear the OA.</span>
              </h2>

              <p
                className="mt-4 text-[15.5px] leading-relaxed max-w-xl"
                style={{ color: "var(--fg-muted)" }}
              >
                CSES builds your algorithmic foundation. When interviews and online assessments
                roll around, use <strong className="font-medium" style={{ color: "var(--fg)" }}>LeetSets</strong> — my curated
                company-wise LeetCode tracker covering <strong className="font-medium" style={{ color: "var(--fg)" }}>100+ companies</strong> with
                structured time-window preparation sets.
              </p>

              <div className="mt-7 flex flex-wrap items-center gap-3">
                <a
                  href="https://leetsets.vercel.app/"
                  target="_blank"
                  rel="noopener noreferrer"
                  className="inline-flex items-center gap-2 px-5 py-2.5 rounded-full text-[14px] font-medium transition-opacity hover:opacity-85"
                  style={{
                    backgroundColor: "var(--fg)",
                    color: "var(--bg)",
                  }}
                >
                  Launch LeetSets
                  <ArrowUpRight className="w-4 h-4" />
                </a>
                <a
                  href="https://leetsets.vercel.app/companies"
                  target="_blank"
                  rel="noopener noreferrer"
                  className="inline-flex items-center gap-2 px-4 py-2.5 rounded-full border text-[13.5px] font-mono transition-colors hover:bg-[var(--bg-subtle)]"
                  style={{
                    borderColor: "var(--border-strong)",
                    color: "var(--fg)",
                  }}
                >
                  Browse companies ↗
                </a>
                <a
                  href="https://leetsets.vercel.app/demo"
                  target="_blank"
                  rel="noopener noreferrer"
                  className="text-[13px] font-mono px-2 py-2 opacity-65 hover:opacity-100 transition-opacity"
                >
                  Live demo →
                </a>
              </div>
            </div>

            {/* Right: crisp feature & timeframe grid */}
            <div className="lg:col-span-5">
              <div
                className="flex items-center gap-3 pb-4 mb-4 border-b"
                style={{ borderColor: "var(--border)" }}
              >
                <div
                  className="w-9 h-9 rounded-lg border flex items-center justify-center font-mono text-[12px] font-semibold"
                  style={{
                    borderColor: "var(--border-strong)",
                    backgroundColor: "var(--bg-subtle)",
                    color: "var(--emerald)",
                  }}
                >
                  LS
                </div>
                <div>
                  <div className="text-[14.5px] font-semibold tracking-tight">
                    LeetSets
                  </div>
                  <div className="font-mono text-[11px]" style={{ color: "var(--fg-subtle)" }}>
                    leetsets.vercel.app
                  </div>
                </div>
              </div>

              <StaggerGrid stagger={0.05} className="grid grid-cols-2 gap-3 mb-4">
                {WINDOWS.map((w) => (
                  <StaggerItem key={w.label}>
                    <motion.div
                      whileHover={{ y: -2 }}
                      transition={{ duration: 0.2, ease: EASE_OUT_EXPO }}
                      className="rounded-xl border p-3.5"
                      style={{
                        borderColor: "var(--border)",
                        backgroundColor: "var(--bg)",
                      }}
                    >
                      <div className="font-mono text-[13px] font-medium">
                        {w.label}
                      </div>
                      <div className="mt-1 text-[11.5px]" style={{ color: "var(--fg-muted)" }}>
                        {w.detail}
                      </div>
                    </motion.div>
                  </StaggerItem>
                ))}
              </StaggerGrid>

              <div
                className="flex flex-wrap items-center gap-x-4 gap-y-2 pt-2 font-mono text-[11px]"
                style={{ color: "var(--fg-subtle)" }}
              >
                <span className="inline-flex items-center gap-1.5">
                  <BriefcaseBusiness className="w-3.5 h-3.5" />
                  100+ companies
                </span>
                <span className="inline-flex items-center gap-1.5">
                  <CalendarClock className="w-3.5 h-3.5" />
                  4 time windows
                </span>
                <span className="inline-flex items-center gap-1.5">
                  <Layers className="w-3.5 h-3.5" />
                  OA &amp; rounds
                </span>
              </div>
            </div>
          </div>
        </div>
      </SectionReveal>
    </section>
  );
}
