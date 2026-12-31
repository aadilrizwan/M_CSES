import type { Metadata } from "next";
import { Inter, JetBrains_Mono } from "next/font/google";
import { Providers } from "@/components/Providers";
import "./globals.css";

const inter = Inter({
  subsets: ["latin"],
  variable: "--font-inter",
  display: "swap",
});

const jetbrainsMono = JetBrains_Mono({
  subsets: ["latin"],
  variable: "--font-jetbrains-mono",
  display: "swap",
});

export const metadata: Metadata = {
  title: {
    default:
      "CSES 400 | Production-Grade C++17 Solutions for Competitive Programmers",
    template: "%s | CSES 400",
  },
  description:
    "All 400 official CSES Problem Set solutions in clean, optimal C++17 across 18 categories. Built for tight time limits with approach notes, exact TC/SC bounds, and fast I/O.",
  keywords: [
    "CSES",
    "CSES Problem Set",
    "CSES solutions",
    "C++17",
    "competitive programming",
    "algorithms",
    "data structures",
    "ICPC",
    "Codeforces",
    "dynamic programming",
    "graph algorithms",
    "segment tree",
    "suffix automaton",
    "heavy-light decomposition",
  ],
  authors: [
    { name: "MA RIZWAN", url: "https://github.com/aadilrizwan/M_CSES" },
  ],
  creator: "MA RIZWAN",
  icons: {
    icon: "/icon.svg",
  },
  openGraph: {
    type: "website",
    title: "CSES 400 - Complete C++17 Solutions Archive",
    description:
      "Every CSES problem solved in clean, optimal C++17 with approach summaries and exact time/space complexity across all 18 sections.",
    siteName: "CSES 400",
  },
  twitter: {
    card: "summary_large_image",
    title: "CSES 400 - Complete C++17 Solutions Archive",
    description:
      "All 400 CSES Problem Set solutions in optimal C++17 - built for competitive programmers.",
  },
};

const themeScript = `
(function() {
  try {
    var stored = localStorage.getItem('cses-theme');
    var prefersDark = window.matchMedia('(prefers-color-scheme: dark)').matches;
    if (stored === 'dark' || (!stored && prefersDark)) {
      document.documentElement.classList.add('dark');
    } else {
      document.documentElement.classList.remove('dark');
    }
  } catch (e) {}
})();
`;

export default function RootLayout({
  children,
}: {
  children: React.ReactNode;
}) {
  return (
    <html
      lang="en"
      className={`${inter.variable} ${jetbrainsMono.variable}`}
      suppressHydrationWarning
    >
      <head>
        <script dangerouslySetInnerHTML={{ __html: themeScript }} />
      </head>
      <body className="font-sans min-h-screen antialiased overflow-x-clip">
        <Providers>{children}</Providers>
      </body>
    </html>
  );
}
