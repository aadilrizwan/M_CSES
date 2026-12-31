export interface SectionInfo {
  name: string;
  slug: string;
  folder: string;
  total: number;
  completed: number;
  index: number;
}

export interface ProblemSummary {
  id: number;
  order: number;
  globalOrder: number;
  title: string;
  section: string;
  sectionSlug: string;
  folder: string;
  file: string;
  relPath: string;
  csesUrl: string;
  status: string;
  approach: string;
  tc: string;
  sc: string;
  lines: number;
  bytes: number;
}

export interface ProblemDetail extends ProblemSummary {
  code: string;
  body: string;
}

export interface FeaturedAlgo {
  id: number;
  tag: string;
  label: string;
  title: string;
  section: string;
  sectionSlug: string;
  tc: string;
  sc: string;
  approach: string;
  lines: number;
  snippet: string;
}

export interface AuditFix {
  problem: string;
  file: string;
  issue: string;
  id: number | null;
}

export interface CatalogData {
  stats: {
    total: number;
    completed: number;
    sections: number;
    totalLines: number;
    totalBytes: number;
    existingCount: number;
    fixedCount: number;
    newCount: number;
    interactiveCount: number;
  };
  sections: SectionInfo[];
  problems: ProblemSummary[];
  featured: FeaturedAlgo[];
  fixes: AuditFix[];
  generatedAt: string;
}
