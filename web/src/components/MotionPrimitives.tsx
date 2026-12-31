"use client";

import {
  motion,
  useScroll,
  useSpring,
  useTransform,
} from "framer-motion";
import { useRef } from "react";

export const EASE_OUT_EXPO: [number, number, number, number] = [0.22, 1, 0.36, 1];

export function ScrollProgressBar() {
  const { scrollYProgress } = useScroll();
  const scaleX = useSpring(scrollYProgress, {
    stiffness: 220,
    damping: 32,
    restDelta: 0.001,
  });

  return (
    <motion.div
      aria-hidden="true"
      className="fixed top-0 left-0 right-0 h-[2px] z-50 origin-left pointer-events-none"
      style={{
        scaleX,
        backgroundColor: "var(--fg)",
      }}
    />
  );
}

/**
 * Animated architectural transition connecting two sections:
 * a crisp vertical stem that draws downwards and a horizontal hairline that sweeps across.
 */
export function SectionTransition({
  index,
  label,
}: {
  index: string;
  label: string;
}) {
  return (
    <div className="relative max-w-6xl mx-auto px-6 md:px-10">
      {/* Vertical connector line */}
      <div className="flex justify-center py-4 md:py-6" aria-hidden="true">
        <motion.div
          className="w-px h-10 md:h-14 origin-top"
          style={{ backgroundColor: "var(--border-strong)" }}
          initial={{ scaleY: 0, opacity: 0 }}
          whileInView={{ scaleY: 1, opacity: 1 }}
          viewport={{ once: true, amount: "some" }}
          transition={{ duration: 0.65, ease: EASE_OUT_EXPO }}
        />
      </div>

      {/* Horizontal sweeping rule with index badge */}
      <div className="flex items-center gap-4 pb-10 md:pb-14">
        <motion.span
          className="font-mono text-[11px] tracking-[0.16em] uppercase tabular-nums shrink-0"
          style={{ color: "var(--fg-muted)" }}
          initial={{ opacity: 0, x: -10 }}
          whileInView={{ opacity: 1, x: 0 }}
          viewport={{ once: true, amount: "some" }}
          transition={{ duration: 0.5, ease: EASE_OUT_EXPO }}
        >
          {index} — {label}
        </motion.span>
        <motion.div
          className="h-px flex-1 origin-left"
          style={{ backgroundColor: "var(--border)" }}
          initial={{ scaleX: 0 }}
          whileInView={{ scaleX: 1 }}
          viewport={{ once: true, amount: "some" }}
          transition={{ duration: 0.85, ease: EASE_OUT_EXPO, delay: 0.08 }}
        />
        <motion.span
          className="w-1.5 h-1.5 rounded-full shrink-0"
          style={{ backgroundColor: "var(--fg-subtle)" }}
          initial={{ scale: 0, opacity: 0 }}
          whileInView={{ scale: 1, opacity: 1 }}
          viewport={{ once: true, amount: "some" }}
          transition={{ duration: 0.4, ease: EASE_OUT_EXPO, delay: 0.45 }}
        />
      </div>
    </div>
  );
}

export function SectionReveal({
  children,
  className = "",
  delay = 0,
  y = 24,
}: {
  children: React.ReactNode;
  className?: string;
  delay?: number;
  y?: number;
}) {
  return (
    <motion.div
      className={className}
      initial={{ opacity: 0, y }}
      whileInView={{ opacity: 1, y: 0 }}
      viewport={{ once: true, amount: "some" }}
      transition={{ duration: 0.7, delay, ease: EASE_OUT_EXPO }}
    >
      {children}
    </motion.div>
  );
}

export function StaggerGrid({
  children,
  className = "",
  stagger = 0.045,
}: {
  children: React.ReactNode;
  className?: string;
  stagger?: number;
}) {
  return (
    <motion.div
      className={className}
      initial="hidden"
      whileInView="visible"
      viewport={{ once: true, amount: "some" }}
      variants={{
        hidden: {},
        visible: {
          transition: {
            staggerChildren: stagger,
          },
        },
      }}
    >
      {children}
    </motion.div>
  );
}

export function StaggerItem({
  children,
  className = "",
}: {
  children: React.ReactNode;
  className?: string;
}) {
  return (
    <motion.div
      className={className}
      variants={{
        hidden: { opacity: 0, y: 18 },
        visible: {
          opacity: 1,
          y: 0,
          transition: { duration: 0.55, ease: EASE_OUT_EXPO },
        },
      }}
    >
      {children}
    </motion.div>
  );
}

/**
 * Scroll-linked vertical depth shift for subtle parallax polish.
 */
export function ParallaxShift({
  children,
  offset = 32,
  className = "",
}: {
  children: React.ReactNode;
  offset?: number;
  className?: string;
}) {
  const ref = useRef<HTMLDivElement>(null);
  const { scrollYProgress } = useScroll({
    target: ref,
    offset: ["start end", "end start"],
  });
  const y = useTransform(scrollYProgress, [0, 1], [offset, -offset]);

  return (
    <div ref={ref} className={className}>
      <motion.div style={{ y }}>{children}</motion.div>
    </div>
  );
}
