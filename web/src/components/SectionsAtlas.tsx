"use client";

import Link from "next/link";
import { motion } from "framer-motion";
import { ArrowUpRight } from "lucide-react";
import type { SectionInfo } from "@/lib/types";
import {
  EASE_OUT_EXPO,
  SectionReveal,
  StaggerGrid,
  StaggerItem,
} from "./MotionPrimitives";

export function SectionsAtlas({ sections }: { sections: SectionInfo[] }) {
  return (
    <section
      id="sections"
      className="max-w-6xl mx-auto px-6 md:px-10 py-8 md:py-12"
    >
      <SectionReveal className="flex flex-col md:flex-row md:items-end justify-between gap-4 mb-10">
        <div>
          <h2 className="text-3xl md:text-4xl font-semibold tracking-[-0.03em]">
            18 categories. Complete coverage.
          </h2>
          <p
            className="mt-3 text-[15px] max-w-xl leading-relaxed"
            style={{ color: "var(--fg-muted)" }}
          >
            From Introductory warmups to the full 2025 expansion - Sliding
            Window, Bitwise Operations, Interactive, Construction, Advanced
            Graph, and Counting Problems.
          </p>
        </div>
        <span
          className="font-mono text-[12px] tabular-nums"
          style={{ color: "var(--fg-subtle)" }}
        >
          400 / 400 solved
        </span>
      </SectionReveal>

      <StaggerGrid
        stagger={0.035}
        className="grid grid-cols-1 sm:grid-cols-2 lg:grid-cols-3 gap-4"
      >
        {sections.map((sec) => (
          <StaggerItem key={sec.slug}>
            <Link
              href={`/sections/${sec.slug}`}
              className="group block h-full rounded-xl border p-5 transition-all duration-300 hover:-translate-y-0.5"
              style={{
                borderColor: "var(--border)",
                backgroundColor: "var(--bg-elevated)",
              }}
            >
              <div className="flex items-start justify-between gap-3">
                <span
                  className="font-mono text-[11px] tabular-nums"
                  style={{ color: "var(--fg-subtle)" }}
                >
                  {String(sec.index).padStart(2, "0")}
                </span>
                <ArrowUpRight
                  className="w-4 h-4 transition-transform duration-300 group-hover:translate-x-0.5 group-hover:-translate-y-0.5"
                  style={{ color: "var(--fg-subtle)" }}
                />
              </div>

              <h3 className="mt-4 text-[16px] font-medium tracking-[-0.015em]">
                {sec.name}
              </h3>
              <p
                className="mt-1 font-mono text-[11.5px] truncate"
                style={{ color: "var(--fg-subtle)" }}
              >
                /{sec.folder}
              </p>

              <div className="mt-6 flex items-center justify-between text-[12px] font-mono tabular-nums">
                <span style={{ color: "var(--fg-muted)" }}>
                  {sec.completed} / {sec.total}
                </span>
                <span style={{ color: "var(--emerald)" }}>100%</span>
              </div>

              <div
                className="mt-2 h-[2px] w-full rounded-full overflow-hidden"
                style={{ backgroundColor: "var(--bg-subtle)" }}
              >
                <motion.div
                  className="h-full origin-left"
                  style={{ backgroundColor: "var(--fg)" }}
                  initial={{ scaleX: 0 }}
                  whileInView={{ scaleX: sec.completed / sec.total }}
                  viewport={{ once: true, amount: "some" }}
                  transition={{
                    duration: 0.75,
                    ease: EASE_OUT_EXPO,
                    delay: 0.1,
                  }}
                />
              </div>
            </Link>
          </StaggerItem>
        ))}
      </StaggerGrid>
    </section>
  );
}
