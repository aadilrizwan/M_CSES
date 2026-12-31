"use client";

import Link from "next/link";
import { ArrowUp } from "lucide-react";
import { SectionReveal } from "./MotionPrimitives";

export function Footer() {
  const scrollToTop = () => {
    window.scrollTo({ top: 0, behavior: "smooth" });
  };

  return (
    <footer
      className="mt-16 border-t"
      style={{ borderColor: "var(--border)" }}
    >
      <SectionReveal className="max-w-6xl mx-auto px-6 md:px-10 py-12 flex flex-col sm:flex-row items-start sm:items-center justify-between gap-6">
        <div className="space-y-1.5">
          <div className="flex items-center gap-2 font-mono text-[13px] font-medium">
            <span className="w-2 h-2 rounded-full" style={{ backgroundColor: "var(--emerald)" }} />
            cses/400
          </div>
          <p className="text-[13px]" style={{ color: "var(--fg-muted)" }}>
            © 2026 MA RIZWAN · C++17 solutions for the{" "}
            <a
              href="https://cses.fi/problemset/list/"
              target="_blank"
              rel="noopener noreferrer"
              className="underline underline-offset-4 hover:opacity-80"
            >
              CSES Problem Set
            </a>{" "}
            · MIT License
          </p>
        </div>

        <div className="flex flex-wrap items-center gap-5 text-[13px] font-mono">
          <Link href="/#sections" className="opacity-70 hover:opacity-100 transition-opacity">
            Sections
          </Link>
          <Link href="/#archive" className="opacity-70 hover:opacity-100 transition-opacity">
            Archive
          </Link>
          <a
            href="https://github.com/aadilrizwan/M_CSES"
            target="_blank"
            rel="noopener noreferrer"
            className="opacity-70 hover:opacity-100 transition-opacity"
          >
            GitHub ↗
          </a>
          <a
            href="https://leetsets.vercel.app/"
            target="_blank"
            rel="noopener noreferrer"
            className="opacity-70 hover:opacity-100 transition-opacity"
            style={{ color: "var(--emerald)" }}
          >
            LeetSets ↗
          </a>
          <button
            type="button"
            onClick={scrollToTop}
            aria-label="Back to top"
            className="w-8 h-8 rounded-full border flex items-center justify-center transition-colors cursor-pointer hover:bg-[var(--bg-subtle)]"
            style={{ borderColor: "var(--border)" }}
          >
            <ArrowUp className="w-3.5 h-3.5" />
          </button>
        </div>
      </SectionReveal>
    </footer>
  );
}
