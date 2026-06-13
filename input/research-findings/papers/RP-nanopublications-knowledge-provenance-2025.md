# Research Paper Digest: Nanopublications + the 2025 Knowledge-Provenance Extension

_ID: RP-nanopublications-knowledge-provenance-2025 · Digested: 2026-06-12 (Round 2) · Stage 01 (Domain Research)_

> Round-2 digest. The 20-year-established prior art for caramel's exact atom (one assertion + provenance + identity), plus the 2025 extension that publishes a citable schema for supporting-AND-conflicting evidence — i.e. the `contradicts` edge caramel is inventing. FINDINGS-SPEC's "no OWL/RDF/SHACL" rejection must be informed by this.

## Citations
- **Core model:** Groth, Gibson, Velterop (2010) and the Nanopublication Guidelines (nanopub.net/guidelines). Three named RDF graphs per nanopublication.
- **2025 extension:** Menotti & Marchesin et al. "Provenance-driven nanopublications: representing source lineage and trust networks for multi-source assertions." *Int. J. Digital Libraries* (2025), doi:10.1007/s00799-025-00431-x. Companion: "Extending Nanopublications with Knowledge Provenance," CEUR Vol-3937 paper10 (2025). https://ceur-ws.org/Vol-3937/paper10.pdf
- **Survey context:** "Bridging the Scientific Knowledge Gap and Reproducibility: A Survey of Provenance, Assertion and Evidence Ontologies," PMC12376154 (2025) — surveys **23 ontologies** (13 assertion/evidence, 10 provenance).
Accessed 2026-06-12 (search summaries + survey HTML; Springer full text gated, CEUR PDF did not parse cleanly — the structural facts below are from the guidelines + survey + abstracts).

## The atom and the structure (what to copy or reject)

**A nanopublication = one atomic assertion + its provenance + its identity, as three named RDF graphs:**
1. **Assertion graph** — the claim itself, as RDF triples (subject–predicate–object). This is the *atom*: the smallest publishable, citable unit of knowledge. Directly analogous to caramel's "one atomic claim per file."
2. **Provenance graph** — how the assertion was derived (e.g. `prov:wasDerivedFrom`, links to the source publication, method, agent). Analogous to caramel's `supported_by` + source chain.
3. **PublicationInfo graph** — metadata about the nanopublication itself (who minted it, when, license, version). Analogous to caramel's frontmatter audit fields (`created_at_graph`, `last_reviewed`, author).

Note (from the survey): unlike SEPIO/ECO, nanopublications have **no explicit `Evidence` class** — they lean entirely on the provenance graph to say how an assertion was derived. So "evidence" in vanilla nanopubs is provenance-by-reference, not a typed evidence object.

## The 2025 knowledge-provenance extension (the contradiction analog)
The classic three-graph model can only represent an assertion derived from **a single source**. The 2025 work adds a **fourth component — knowledge provenance** — for assertions derived "from a body of knowledge that can comprehend supporting AND conflicting pieces of evidence" (e.g. truth-discovery / aggregation algorithms that fuse multiple, possibly disagreeing, sources). This is a **published, citable schema for representing that an assertion is contested** — exactly the role of caramel's `contradicts` edge and `confidence: contested`. Caramel is not inventing the need; it is choosing a lighter serialization for it.

## Serialization
RDF/triples (TriG, N-Quads). Heavy: requires an RDF store or at least RDF tooling, IRIs for every entity, and ontology alignment to be interoperable. This is precisely the weight FINDINGS-SPEC's "no OWL/RDF/SHACL" cap rejects.

## Informed justification for caramel's markdown-frontmatter-over-RDF choice
With this prior art now engaged, the markdown choice is defensible on three concrete grounds, not asserted blindly:
1. **Author/consumer is dual human+LLM, locally.** Nanopubs optimize for *global* machine interoperability across a federated network. Caramel's findings are read by one project's coder/reviewer and by humans at a gate — the markdown *body* is the human report, the frontmatter is the routable contract. RDF would add IRI/ontology overhead with no in-project payoff (caramel explicitly is "no server, 10²–10³ nodes").
2. **The hard part is semantic, not structural.** The survey's 23 ontologies show the field's effort goes into *evidence/assertion typing*; caramel pushes that to LLM judges (Level-3) + human adjudication, where RDF gives nothing.
3. **Lighter peers are converging on markdown.** GROUNDING.md (2026) chose compact markdown explicitly for human governance; caramel sits between GROUNDING.md (prose, document-scoped) and nanopubs (RDF, atom-scoped) — atomic like nanopubs, markdown like GROUNDING.md.
**But borrow two ideas:** (a) the three/four-graph *separation of concerns* (assertion vs provenance vs identity vs contested-ness) maps cleanly onto FINDINGS-SPEC's `claim` / `supported_by` / audit-fields / `contradicts` — keep that separation explicit; (b) nanopub *versioning/retraction* semantics are a mature reference for caramel's `superseded`/`retracted` lifecycle.

## Architectural implications

| Implication | What it means for caramel | Confidence | Finding |
|---|---|---|---|
| The atom (assertion+provenance+identity) is established prior art | FINDINGS-SPEC's claim-per-file is not novel; the novelty is routing+gate, not the atom | established | RF-2026-06-12-010, RF-005 (updated) |
| A citable schema for supporting+conflicting evidence already exists (2025) | `contradicts`/`contested` is borrowing a known idea, not inventing one — frame it as such; consider their separation into a distinct provenance facet | established | RF-2026-06-12-010 |
| RDF rejection is now informed, not blind | Record the justification above in domain.md §7 so FINDINGS-SPEC's cap is defensible | established | RF-2026-06-12-010 |

## Evidence quality
Mixed-access: core model and survey are solid and open (nanopub.net guidelines; PMC survey of 23 ontologies). The 2025 extension's fine-grained predicate names were not fully re-derived (Springer gated, CEUR PDF binary). Structural claims (4th graph = knowledge provenance for supporting+conflicting evidence) are confirmed via two independent summaries; exact predicate IRIs are UNVERIFIED.

## Cross-references
- Concepts (CONCEPTS.md): knowledge storage model, markdown-not-RDF, contradiction representation.
- Related findings: RF-2026-06-12-010 (storage format), RF-2026-06-12-008 (Kosmos store), RF-2026-06-12-009 (GROUNDING.md).
