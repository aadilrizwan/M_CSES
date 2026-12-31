import { NextResponse } from "next/server";

export const dynamic = "force-dynamic";

const COUNTER_KEY = "cses:site:visitors";

function getRedisConfig() {
  const url =
    process.env.UPSTASH_REDIS_REST_URL || process.env.KV_REST_API_URL || "";
  const token =
    process.env.UPSTASH_REDIS_REST_TOKEN || process.env.KV_REST_API_TOKEN || "";
  if (!url || !token) return null;
  return { url: url.replace(/\/+$/, ""), token };
}

async function runRedisCommand(command: string[]) {
  const cfg = getRedisConfig();
  if (!cfg) return null;

  const res = await fetch(cfg.url, {
    method: "POST",
    headers: {
      Authorization: `Bearer ${cfg.token}`,
      "Content-Type": "application/json",
    },
    body: JSON.stringify(command),
    cache: "no-store",
  });

  if (!res.ok) {
    throw new Error(`Redis REST error: ${res.status}`);
  }

  const data = (await res.json()) as { result?: number | string | null };
  const parsed = Number(data?.result ?? 0);
  return Number.isFinite(parsed) ? parsed : 0;
}

export async function GET() {
  const cfg = getRedisConfig();
  if (!cfg) {
    return NextResponse.json(
      { count: null, configured: false },
      { headers: { "Cache-Control": "no-store" } }
    );
  }

  try {
    const count = await runRedisCommand(["GET", COUNTER_KEY]);
    return NextResponse.json(
      { count: count ?? 0, configured: true },
      { headers: { "Cache-Control": "no-store" } }
    );
  } catch {
    return NextResponse.json(
      { count: null, configured: true },
      { status: 500, headers: { "Cache-Control": "no-store" } }
    );
  }
}

export async function POST() {
  const cfg = getRedisConfig();
  if (!cfg) {
    return NextResponse.json(
      { count: null, configured: false },
      { headers: { "Cache-Control": "no-store" } }
    );
  }

  try {
    const count = await runRedisCommand(["INCR", COUNTER_KEY]);
    return NextResponse.json(
      { count: count ?? 0, configured: true },
      { headers: { "Cache-Control": "no-store" } }
    );
  } catch {
    return NextResponse.json(
      { count: null, configured: true },
      { status: 500, headers: { "Cache-Control": "no-store" } }
    );
  }
}
