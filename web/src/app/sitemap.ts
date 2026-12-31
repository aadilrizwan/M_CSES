import type { MetadataRoute } from "next";
import { getCatalog } from "@/lib/data";

export const dynamic = "force-static";

export default function sitemap(): MetadataRoute.Sitemap {
  const baseUrl = process.env.NEXT_PUBLIC_SITE_URL || "https://github.com/aadilrizwan/M_CSES";
  const catalog = getCatalog();

  const staticRoutes: MetadataRoute.Sitemap = [
    {
      url: baseUrl,
      changeFrequency: "monthly",
      priority: 1,
    },
  ];

  const sectionRoutes: MetadataRoute.Sitemap = catalog.sections.map((s) => ({
    url: `${baseUrl}/sections/${s.slug}`,
    changeFrequency: "monthly",
    priority: 0.8,
  }));

  const problemRoutes: MetadataRoute.Sitemap = catalog.problems.map((p) => ({
    url: `${baseUrl}/problems/${p.id}`,
    changeFrequency: "monthly",
    priority: 0.6,
  }));

  return [...staticRoutes, ...sectionRoutes, ...problemRoutes];
}
