import Link from "next/link";
import { notFound } from "next/navigation";
import { ArrowLeft, ArrowUpRight } from "lucide-react";
import { getCatalog } from "@/lib/data";
import { Navbar } from "@/components/Navbar";
import { Footer } from "@/components/Footer";
import {
  ScrollProgressBar,
  SectionReveal,
  StaggerGrid,
  StaggerItem,
} from "@/components/MotionPrimitives";

export function generateStaticParams() {
  const catalog = getCatalog();
  return catalog.sections.map((s) => ({ slug: s.slug }));
}

export async function generateMetadata({
  params,
}: {
  params: Promise<{ slug: string }>;
}) {
  const { slug } = await params;
  const catalog = getCatalog();
  const sec = catalog.sections.find((s) => s.slug === slug);
  if (!sec) return { title: "Section Not Found - CSES 400" };
  return {
    title: `${sec.name} - CSES 400`,
    description: `All ${sec.total} C++17 solutions for CSES ${sec.name}.`,
  };
}

export default async function SectionPage({
  params,
}: {
  params: Promise<{ slug: string }>;
}) {
  const { slug } = await params;
  const catalog = getCatalog();
  const sec = catalog.sections.find((s) => s.slug === slug);
  if (!sec) notFound();

  const items = catalog.problems.filter((p) => p.sectionSlug === slug);

  return (
    <div className="min-h-screen flex flex-col">
      <ScrollProgressBar />
      <Navbar minimal />

      <main className="flex-1 max-w-5xl w-full mx-auto px-6 md:px-10 py-10 md:py-14">
        <SectionReveal y={14}>
          <Link
            href="/#sections"
            className="inline-flex items-center gap-1.5 text-[12.5px] font-mono mb-8 opacity-70 hover:opacity-100 transition-opacity"
          >
            <ArrowLeft className="w-3.5 h-3.5" />
            All 18 sections
          </Link>

          <div
            className="flex flex-col sm:flex-row sm:items-end justify-between gap-4 pb-8 border-b"
            style={{ borderColor: "var(--border)" }}
          >
            <div>
              <div
                className="font-mono text-[11px] uppercase tracking-[0.14em] mb-2"
                style={{ color: "var(--fg-subtle)" }}
              >
                Section {String(sec.index).padStart(2, "0")} · /{sec.folder}
              </div>
              <h1 className="text-3xl md:text-4xl font-semibold tracking-[-0.03em]">
                {sec.name}
              </h1>
            </div>
            <div
              className="font-mono text-[13px] tabular-nums"
              style={{ color: "var(--emerald)" }}
            >
              {sec.completed} / {sec.total} solved
            </div>
          </div>
        </SectionReveal>

        <StaggerGrid stagger={0.025} className="mt-8 space-y-2.5">
          {items.map((p) => {
            const isFixed = p.status.startsWith("Fixed");
            return (
              <StaggerItem key={p.id}>
                <Link
                  href={`/problems/${p.id}`}
                  className="group rounded-xl border px-5 py-4 flex flex-col md:flex-row md:items-center justify-between gap-3 transition-all duration-200 hover:-translate-y-0.5 hover:bg-[var(--bg-subtle)]"
                  style={{
                    borderColor: "var(--border)",
                    backgroundColor: "var(--bg-elevated)",
                  }}
                >
                  <div className="flex items-start md:items-center gap-4 min-w-0">
                    <span
                      className="font-mono text-[12px] tabular-nums w-6 shrink-0"
                      style={{ color: "var(--fg-subtle)" }}
                    >
                      {String(p.order).padStart(2, "0")}
                    </span>
                    <div className="min-w-0">
                      <div className="flex items-center gap-2">
                        <span className="font-medium text-[15px] truncate">
                          {p.title}
                        </span>
                        <span
                          className="font-mono text-[11px]"
                          style={{ color: "var(--fg-subtle)" }}
                        >
                          #{p.id}
                        </span>
                      </div>
                      {p.approach && (
                        <p
                          className="mt-0.5 text-[13px] truncate max-w-xl"
                          style={{ color: "var(--fg-muted)" }}
                        >
                          {p.approach}
                        </p>
                      )}
                    </div>
                  </div>

                  <div className="flex items-center gap-3 pl-10 md:pl-0 shrink-0">
                    {p.tc && (
                      <span
                        className="font-mono text-[11.5px] hidden sm:inline"
                        style={{ color: "var(--fg-muted)" }}
                      >
                        {p.tc}
                      </span>
                    )}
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
                      {isFixed
                        ? "Fixed"
                        : p.status.includes("Interactive")
                          ? "Interactive"
                          : p.status.startsWith("Existing")
                            ? "Existing"
                            : "Verified"}
                    </span>
                    <ArrowUpRight
                      className="w-4 h-4 transition-transform group-hover:translate-x-0.5 group-hover:-translate-y-0.5"
                      style={{ color: "var(--fg-subtle)" }}
                    />
                  </div>
                </Link>
              </StaggerItem>
            );
          })}
        </StaggerGrid>
      </main>

      <Footer />
    </div>
  );
}
