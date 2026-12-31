import { getCatalog } from "@/lib/data";
import { Navbar } from "@/components/Navbar";
import { HeroSection } from "@/components/HeroSection";
import { FeaturedAlgorithms } from "@/components/FeaturedAlgorithms";
import { SectionsAtlas } from "@/components/SectionsAtlas";
import { ProblemExplorer } from "@/components/ProblemExplorer";
import { LeetSetsSection } from "@/components/LeetSetsSection";
import { Footer } from "@/components/Footer";
import { ScrollProgressBar, SectionTransition } from "@/components/MotionPrimitives";

export default function HomePage() {
  const catalog = getCatalog();

  return (
    <div className="min-h-screen flex flex-col">
      <ScrollProgressBar />
      <Navbar />

      <main className="flex-1">
        <HeroSection stats={catalog.stats} />

        <SectionTransition index="01" label="Featured Algorithms" />
        <FeaturedAlgorithms items={catalog.featured} />

        <SectionTransition index="02" label="Problem Atlas" />
        <SectionsAtlas sections={catalog.sections} />

        <SectionTransition index="03" label="Complete Archive" />
        <ProblemExplorer problems={catalog.problems} sections={catalog.sections} />

        <SectionTransition index="04" label="Interview Prep" />
        <LeetSetsSection />
      </main>

      <Footer />
    </div>
  );
}
