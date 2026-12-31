"use client";

import { useEffect, useState } from "react";
import { motion } from "framer-motion";
import { Users } from "lucide-react";
import { EASE_OUT_EXPO } from "./MotionPrimitives";

const SESSION_KEY = "cses-counted-visit";

export function VisitorCounter() {
  const [count, setCount] = useState<number | null>(null);

  useEffect(() => {
    let active = true;

    const load = async () => {
      try {
        let alreadyCounted = false;
        try {
          alreadyCounted = sessionStorage.getItem(SESSION_KEY) === "1";
        } catch {
          alreadyCounted = false;
        }

        const res = await fetch("/api/views", {
          method: alreadyCounted ? "GET" : "POST",
          cache: "no-store",
        });
        if (!res.ok) return;

        const data = (await res.json()) as {
          count: number | null;
          configured?: boolean;
        };

        if (active && typeof data.count === "number") {
          setCount(data.count);
          if (!alreadyCounted) {
            try {
              sessionStorage.setItem(SESSION_KEY, "1");
            } catch {
              // ignore storage errors
            }
          }
        }
      } catch {
        // fail silently when offline or unconfigured
      }
    };

    load();
    return () => {
      active = false;
    };
  }, []);

  if (count === null) return null;

  return (
    <motion.div
      initial={{ opacity: 0, y: -8 }}
      animate={{ opacity: 1, y: 0 }}
      transition={{ duration: 0.5, ease: EASE_OUT_EXPO }}
      className="flex justify-center mb-10 md:mb-12"
    >
      <div
        className="inline-flex items-center gap-2 px-3.5 py-1.5 rounded-full border text-[12px] font-mono backdrop-blur-sm"
        style={{
          borderColor: "var(--border)",
          backgroundColor: "color-mix(in srgb, var(--bg-elevated) 85%, transparent)",
          color: "var(--fg-muted)",
        }}
      >
        <span
          className="w-1.5 h-1.5 rounded-full animate-pulse"
          style={{ backgroundColor: "var(--emerald)" }}
        />
        <Users className="w-3.5 h-3.5" style={{ color: "var(--fg-subtle)" }} />
        <span className="tabular-nums font-medium" style={{ color: "var(--fg)" }}>
          {count.toLocaleString()}
        </span>
        <span>{count === 1 ? "visitor" : "visitors"}</span>
      </div>
    </motion.div>
  );
}
