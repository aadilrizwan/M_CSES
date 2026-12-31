import Link from "next/link";
import { Navbar } from "@/components/Navbar";
import { Footer } from "@/components/Footer";

export default function NotFound() {
  return (
    <div className="min-h-screen flex flex-col">
      <Navbar minimal />
      <main className="flex-1 flex flex-col items-center justify-center px-6 py-24 text-center">
        <span className="font-mono text-[12px] tracking-[0.16em] uppercase" style={{ color: "var(--fg-subtle)" }}>
          404 — Not Found
        </span>
        <h1 className="mt-3 text-3xl md:text-4xl font-semibold tracking-[-0.03em]">
          This problem isn&apos;t in the archive.
        </h1>
        <p className="mt-3 text-[15px] max-w-md" style={{ color: "var(--fg-muted)" }}>
          All 400 CSES solutions live on the homepage index.
        </p>
        <Link
          href="/"
          className="mt-8 px-5 py-2.5 rounded-full text-[13.5px] font-medium transition-opacity hover:opacity-85"
          style={{ backgroundColor: "var(--fg)", color: "var(--bg)" }}
        >
          Back to archive
        </Link>
      </main>
      <Footer />
    </div>
  );
}
