"use client";

import Link from "next/link";
import { motion } from "framer-motion";
import { Github, Moon, Sun } from "lucide-react";
import { useTheme } from "./Providers";
import { EASE_OUT_EXPO } from "./MotionPrimitives";

export function Navbar({ minimal = false }: { minimal?: boolean }) {
  const { theme, toggleTheme } = useTheme();

  return (
    <motion.header
      initial={{ opacity: 0, y: -12 }}
      animate={{ opacity: 1, y: 0 }}
      transition={{ duration: 0.6, ease: EASE_OUT_EXPO }}
      className="sticky top-0 z-40 backdrop-blur-md border-b"
      style={{
        backgroundColor: "color-mix(in srgb, var(--bg) 82%, transparent)",
        borderColor: "var(--border)",
      }}
    >
      <div className="max-w-6xl mx-auto px-6 md:px-10 h-16 flex items-center justify-between">
        <Link
          href="/"
          className="flex items-center gap-2.5 group"
        >
          <span
            className="w-2 h-2 rounded-full transition-transform duration-300 group-hover:scale-125"
            style={{ backgroundColor: "var(--emerald)" }}
          />
          <span className="font-mono text-sm font-medium tracking-tight">
            cses<span style={{ color: "var(--fg-subtle)" }}>/400</span>
          </span>
        </Link>

        {!minimal && (
          <nav className="hidden md:flex items-center gap-7 text-[13px]">
            {[
              { href: "#featured", label: "Featured" },
              { href: "#sections", label: "Sections" },
              { href: "#archive", label: "Archive" },
            ].map((item) => (
              <a
                key={item.href}
                href={item.href}
                className="transition-colors duration-200 hover:opacity-100 opacity-65"
                style={{ color: "var(--fg)" }}
              >
                {item.label}
              </a>
            ))}
          </nav>
        )}

        <div className="flex items-center gap-2.5">
          <a
            href="https://leetsets.vercel.app/"
            target="_blank"
            rel="noopener noreferrer"
            aria-label="LeetSets"
            className="inline-flex items-center gap-1.5 text-[12px] font-mono px-2.5 py-1 rounded-full border transition-colors duration-200 hover:opacity-100 opacity-90"
            style={{
              borderColor: "var(--border-strong)",
              color: "var(--fg)",
              backgroundColor: "var(--bg-elevated)",
            }}
          >
            <span
              className="w-1.5 h-1.5 rounded-full"
              style={{ backgroundColor: "var(--emerald)" }}
            />
            <span>LeetSets</span>
            <span style={{ color: "var(--fg-subtle)" }}>↗</span>
          </a>
          <a
            href="https://github.com/aadilrizwan/M_CSES"
            target="_blank"
            rel="noopener noreferrer"
            aria-label="GitHub repository"
            className="inline-flex items-center gap-1.5 text-[12px] font-mono px-2.5 py-1 rounded-full border transition-colors duration-200 hover:opacity-100 opacity-75"
            style={{
              borderColor: "var(--border)",
              color: "var(--fg)",
            }}
          >
            <Github className="w-3.5 h-3.5" />
            <span className="hidden sm:inline">GitHub</span>
          </a>
          <a
            href="https://cses.fi/problemset/list/"
            target="_blank"
            rel="noopener noreferrer"
            className="hidden sm:inline-flex text-[12px] font-mono px-2.5 py-1 rounded-full border transition-colors duration-200 hover:opacity-100 opacity-75"
            style={{
              borderColor: "var(--border)",
              color: "var(--fg)",
            }}
          >
            cses.fi ↗
          </a>
          <button
            type="button"
            onClick={toggleTheme}
            aria-label="Toggle color theme"
            className="w-8 h-8 rounded-full border flex items-center justify-center transition-colors duration-200 cursor-pointer"
            style={{
              borderColor: "var(--border)",
              color: "var(--fg)",
              backgroundColor: "var(--bg-elevated)",
            }}
          >
            {theme === "dark" ? (
              <Sun className="w-3.5 h-3.5" />
            ) : (
              <Moon className="w-3.5 h-3.5" />
            )}
          </button>
        </div>
      </div>
    </motion.header>
  );
}
