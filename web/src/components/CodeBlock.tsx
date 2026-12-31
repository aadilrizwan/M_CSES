"use client";

import { useMemo, useState } from "react";
import { Check, Copy, Download } from "lucide-react";
import { tokenizeCppLine } from "@/lib/cpp-highlight";

export function CodeBlock({
  code,
  filename,
  showLineNumbers = true,
  maxHeight,
  downloadable = false,
}: {
  code: string;
  filename?: string;
  showLineNumbers?: boolean;
  maxHeight?: string;
  downloadable?: boolean;
}) {
  const [copied, setCopied] = useState(false);

  const lines = useMemo(() => code.replace(/\r\n/g, "\n").split("\n"), [code]);
  const tokenized = useMemo(() => lines.map(tokenizeCppLine), [lines]);

  const handleCopy = async () => {
    try {
      await navigator.clipboard.writeText(code);
      setCopied(true);
      setTimeout(() => setCopied(false), 1800);
    } catch {
      // clipboard unavailable
    }
  };

  const handleDownload = () => {
    const blob = new Blob([code], { type: "text/plain;charset=utf-8" });
    const url = URL.createObjectURL(blob);
    const a = document.createElement("a");
    a.href = url;
    a.download = filename || "solution.cpp";
    a.click();
    URL.revokeObjectURL(url);
  };

  return (
    <div
      className="rounded-xl border overflow-hidden"
      style={{
        borderColor: "var(--border)",
        backgroundColor: "var(--code-bg)",
      }}
    >
      {/* Top chrome bar */}
      <div
        className="flex items-center justify-between px-4 py-2.5 border-b"
        style={{
          borderColor: "var(--border)",
          backgroundColor: "var(--bg-elevated)",
        }}
      >
        <div className="flex items-center gap-2.5 min-w-0">
          <div className="flex items-center gap-1.5" aria-hidden="true">
            <span className="w-2.5 h-2.5 rounded-full" style={{ backgroundColor: "var(--border-strong)" }} />
            <span className="w-2.5 h-2.5 rounded-full" style={{ backgroundColor: "var(--border-strong)" }} />
            <span className="w-2.5 h-2.5 rounded-full" style={{ backgroundColor: "var(--border-strong)" }} />
          </div>
          {filename && (
            <span
              className="font-mono text-[12px] truncate ml-1"
              style={{ color: "var(--fg-muted)" }}
            >
              {filename}
            </span>
          )}
        </div>

        <div className="flex items-center gap-1.5 shrink-0">
          {downloadable && (
            <button
              type="button"
              onClick={handleDownload}
              className="inline-flex items-center gap-1.5 text-[11px] font-mono px-2.5 py-1 rounded-md border transition-colors cursor-pointer"
              style={{
                borderColor: "var(--border)",
                color: "var(--fg-muted)",
              }}
              aria-label="Download C++ file"
            >
              <Download className="w-3 h-3" />
              .cpp
            </button>
          )}
          <button
            type="button"
            onClick={handleCopy}
            className="inline-flex items-center gap-1.5 text-[11px] font-mono px-2.5 py-1 rounded-md border transition-colors cursor-pointer"
            style={{
              borderColor: "var(--border)",
              color: copied ? "var(--emerald)" : "var(--fg-muted)",
            }}
            aria-label="Copy source code"
          >
            {copied ? <Check className="w-3 h-3" /> : <Copy className="w-3 h-3" />}
            {copied ? "Copied" : "Copy"}
          </button>
        </div>
      </div>

      {/* Code area */}
      <div
        className="overflow-auto py-4 text-[12.5px] md:text-[13px] leading-[1.65] font-mono"
        style={maxHeight ? { maxHeight } : undefined}
      >
        <table className="border-collapse w-full">
          <tbody>
            {tokenized.map((toks, idx) => (
              <tr key={idx}>
                {showLineNumbers && (
                  <td
                    className="select-none text-right pr-4 pl-4 align-top tabular-nums"
                    style={{
                      color: "var(--code-line)",
                      width: "1%",
                      userSelect: "none",
                    }}
                  >
                    {idx + 1}
                  </td>
                )}
                <td className="pr-5 whitespace-pre" style={{ paddingLeft: showLineNumbers ? undefined : "1rem" }}>
                  {toks.length === 0 ? (
                    " "
                  ) : (
                    toks.map((t, j) => (
                      <span key={j} className={`tok-${t.type}`}>
                        {t.value}
                      </span>
                    ))
                  )}
                </td>
              </tr>
            ))}
          </tbody>
        </table>
      </div>
    </div>
  );
}
