# Competitor Research - Iris.ai and the Trusted Enterprise Knowledge Layer

> 🗄 **SUPERSEDED (2026-06-16).** Consolidated into the canonical [competitor-landscape.md](../specs/strategy/competitor-landscape.md). Kept for history.

_Created: 2026-06-16._

## Executive Takeaway

Iris.ai is a serious adjacent competitor and positioning warning for Caramel.

Iris.ai has moved from scientific literature tooling into a broader enterprise platform pitch:
an "AI knowledge foundation" for regulated enterprises. Their public positioning now covers
knowledge extraction, contextual grounding, expert validation, knowledge graphs, LLM evaluation,
agentic workflows, auditability, and regulated-industry deployment. That overlaps heavily with
Caramel's older "verified knowledge layer" language.

Caramel should not try to out-Iris Iris on generic enterprise knowledge foundations. Iris.ai is
better capitalized, has enterprise case studies, and appears much further along on ingestion,
document parsing, enterprise sales, and broad AI-ready data infrastructure.

The practical wedge for Caramel is narrower:

> Caramel is a contract/workflow warrant gate for high-stakes business decisions, starting with
> construction invoice checking. It does not just retrieve or structure knowledge; it makes private
> contract rules into explicit, source-backed claims that an agent must cite or flag before approving,
> rejecting, or coding business logic.

## Iris.ai: What They Are Now

Iris.ai's homepage now positions the company as an "AI Knowledge Foundation for Regulated
Enterprises," aimed at turning complex enterprise data into trustworthy AI. They explicitly frame the
enterprise AI bottleneck as missing knowledge/context, governance gaps, hallucination risk, and pilots
that fail to scale.

Their platform story has four layers:

1. Extract and contextualize enterprise data.
2. Validate and refine with expert feedback.
3. Control output using LLM evaluation and guardrails.
4. Deliver context-aware, decision-ready outputs for agents and copilots.

They claim an enterprise knowledge graph, source traceability, explainable reasoning paths, LLM
evaluation, model-agnostic flexibility, and regulated-industry governance.

Sources:

- Iris.ai homepage: https://iris.ai/
- Axion product page: https://iris.ai/products/axion
- Enterprise AI alignment / Neuralith article: https://iris.ai/blog/enterprise-ai-alignment-agentic-workflows
- RSpace Extract tool docs: https://iris.ai/help-center/rspace/overview-of-the-extract-tool

## Iris.ai Product Lines

### Axion

Axion is the ingestion and structuring layer. It turns unstructured enterprise data such as PDFs,
reports, images, graphs, tables, patents, and financial documents into structured, machine-readable
knowledge. Iris.ai markets it as an AI-ready data foundation for RAG, agents, and decision-support
systems.

Important claims from public materials:

- supports PDFs, Word, Excel, PowerPoint, plain text, HTML, OCR images, graphs/charts, and connected
  platforms such as SharePoint, Google Drive, and S3;
- offers industry-specific schema templates for legal contracts, patents, clinical trials, financial
  statements, and more;
- claims 90%+ precision in real-world enterprise deployments;
- has a built-in self-assessment module and flags items for human review;
- offers API, on-premise, and cloud deployment;
- states ISO 27001, GDPR compliance, private cloud/on-prem options, encryption, RBAC, and audit
  logging.

This is directly relevant to Caramel because document ingestion and extraction are still Caramel's
missing product half.

### RSpace

RSpace is the research/R&D workspace: Explore, Analyze, Filter, Summarize, Extract. The historic
Iris.ai wedge was scientific literature discovery and structured extraction from research documents.
Public use cases include medical writing, patent analysis, pharmacovigilance/regulatory affairs,
agriculture, and literature review.

The Extract tool is especially relevant: it uses predefined output data layouts, extracts variables
from full-text documents, links data points across documents, normalizes units, and enriches extracted
data with context.

This is not Caramel's current practical market, but it is an existence proof that structured
extraction + expert workflow is a real buyer pain.

### Neuralith

Neuralith is Iris.ai's enterprise agentic workflow/orchestration layer. Their public description says
it combines LLMs, dynamic retrieval strategies, modular agents, evaluation, prompt tuning, audit
trails, and on-prem/VPC deployment.

Their language is close to Caramel's old "agentic pipelines + warranted knowledge" framing:

- custom workflows, not chatbots;
- multi-agent architecture;
- multi-RAG over semantic search, keyword retrieval, metadata parsing, and knowledge graphs;
- built-in evaluation and auditability;
- domain-specific workflow alignment.

Caramel should assume Iris.ai can sell "trusted enterprise agents over private knowledge" better than
a small project can, unless Caramel narrows to a more operational wedge.

## Iris.ai Traction Signals

Public signals:

- Series A of EUR 7.64M announced in May 2024, bringing total funding to about EUR 16M.
- Lead investor listed as Silverline Capital, matched by European Innovation Council Accelerator
  Fund.
- Case studies shown for ArcelorMittal, Finnish Food Authority / public sector, and a leading global
  telecom.
- Homepage claims 330M+ documents securely ingested, 200,000+ answers evaluated on 50+ use cases,
  35%+ LLM usage cost savings, and 80%+ AI go-to-market acceleration.
- Axion page claims ArcelorMittal cut patent review data preparation by 90% and achieved 94%
  precision in extraction.

These are company claims, not independently audited facts. Still, they are strong enough to treat
Iris.ai as commercially real.

Sources:

- Funding announcement: https://iris.ai/blog/european-scientific-ai-startup-iris-ai-raises-7-64million-with-its-series-a-funding-round
- Case studies page: https://iris.ai/case-studies
- Axion product page: https://iris.ai/products/axion

## Market Map

### 1. Scientific and R&D Research Automation

Players:

- Iris.ai RSpace
- Elicit
- FutureHouse
- Semantic Scholar-style discovery tools
- SciSpace / Consensus / scite / Litmaps / Research Rabbit
- PaperQA-style open-source workflows

Buyer pain:

- literature review;
- systematic review screening;
- prior art;
- patent landscapes;
- data extraction from papers;
- pharmacovigilance and regulatory literature monitoring.

Notable signals:

- Elicit supports systematic review steps including screening and data extraction, and claims
  researchers report up to 80% time savings.
- FutureHouse launched specialized scientific agents such as Crow, Falcon, Owl, and Phoenix for
  literature search, deep reviews, precedent search, and chemistry planning.

Caramel implication:

This space is real, but it is crowded and not the best immediate traction path. Caramel should not
lead with scientific literature review right now.

Sources:

- Elicit homepage: https://elicit.com/
- Elicit systematic review: https://elicit.com/blog/systematic-review
- FutureHouse platform launch: https://www.futurehouse.org/research-announcements/launching-futurehouse-platform-ai-agents

### 2. Enterprise Knowledge Foundation / RAG / Agent Infrastructure

Players:

- Iris.ai Axion + Neuralith
- Glean
- Hebbia
- Unstructured
- LlamaIndex / LlamaParse / LlamaCloud
- Contextual AI
- Vectara
- Microsoft/Google/ServiceNow/Salesforce enterprise AI layers

Buyer pain:

- unstructured enterprise data;
- source-grounded answers;
- permission-aware search;
- document parsing;
- enterprise knowledge graphs;
- agentic workflows;
- hallucination/evaluation controls.

Notable signals:

- Glean positions around enterprise knowledge, systems, context, and an Enterprise Graph.
- Hebbia's Matrix ingests structured and unstructured data and runs document workflows in a
  spreadsheet-like analysis interface.
- Unstructured is a pure ingestion/ETL layer for GenAI-ready data.
- LlamaIndex has moved toward agentic document processing, OCR, extraction, and workflows.
- Contextual AI and Vectara compete on grounded generation and hallucination measurement.

Caramel implication:

"Trusted AI over enterprise knowledge" is too broad. Big, funded companies already occupy it.
Caramel should integrate or borrow from this layer, not compete head-on.

Sources:

- Glean: https://www.glean.com/
- Glean Enterprise Graph: https://www.glean.com/product/enterprise-graph
- Hebbia: https://www.hebbia.com/
- a16z on Hebbia Matrix: https://a16z.com/announcement/investing-in-hebbia/
- Unstructured: https://unstructured.io/
- LlamaIndex: https://www.llamaindex.ai/
- Contextual AI GLM: https://contextual.ai/blog/introducing-grounded-language-model/
- Vectara hallucination model: https://www.vectara.com/blog/measuring-hallucinations-in-rag-systems

### 3. Contract Intelligence and CLM

Players:

- Icertis
- Ironclad
- Workday Contract Intelligence / Evisort AI
- Luminance
- LegalOn
- Kira / Litera ecosystem
- Juro / Sirion / Agiloft / DocuSign CLM

Buyer pain:

- contract repository intelligence;
- clause extraction;
- obligation tracking;
- contract drafting and redlining;
- risk review;
- portfolio analytics;
- compliance monitoring;
- contract renewal and commercial leakage.

Notable signals:

- Icertis markets "AI-native contract intelligence" with agent-powered drafting, structured
  contract operation, and continuous portfolio analysis.
- Ironclad says its AI detects clauses, extracts custom properties, assists drafting/redlining,
  imports executed contracts, and performs contract analytics.
- Workday Contract Intelligence, powered by Evisort, emphasizes "Ask AI" across contracts, custom
  AI models, advanced search, dashboards, integrations, and source-linked answers.
- Luminance claims legal-grade AI across contract review, generation, business query response, and
  legal workflows.

Caramel implication:

Contract AI is a very crowded category. A generic "AI contract review" product would be a weak
position. The opening is narrower: post-contract operational checking, where contracts become
executable warrant rules for invoices, payments, claims, pricing, or entitlements.

Sources:

- Icertis: https://www.icertis.com/
- Ironclad AI overview: https://support.ironcladapp.com/hc/en-us/articles/12947738534935-Ironclad-AI-Overview
- Workday Contract Intelligence / Evisort: https://www.workday.com/en-us/products/contract-management/contract-intelligence.html
- Luminance: https://www.luminance.com/

### 4. Construction Contract and Invoice Workflow

Players:

- Document Crunch / Trimble
- Procore
- Field Materials
- inBuild
- LegalOn construction contract review
- Trunk Tools / other construction AI assistants

Buyer pain:

- contract risk review;
- payment disputes;
- notification failures;
- specification non-compliance;
- invoice review;
- PO/invoice matching;
- change-order and commitment matching;
- backup documentation;
- payment terms and retainage.

Notable signals:

- Document Crunch is explicitly purpose-built for construction contract review and risk management.
- Trimble announced the acquisition of Document Crunch in April 2026. Trimble described Document
  Crunch as addressing payment disputes, specification non-compliance, notification failures, and
  critical risk provisions, and said it can become a "contractual rule set" for Trimble Construction
  One.
- Procore Invoice Management handles invoice collection, review, approval, backup documentation, and
  integrated project financial workflows.
- Field Materials claims PO and invoice processing automation in Procore, including matching invoices
  to POs and verification.
- inBuild focuses on AI-powered invoice automation and syncing invoices to project/vendor/commitment
  records in Procore.

Caramel implication:

This is the most important discovery. The exact practical wedge the operator identified is already a
recognized market pain. Document Crunch/Trimble is the strongest warning: "construction contract AI"
is not empty. However, there may still be room for a focused benchmark/product around invoice
checking with auditable contract-rule findings, especially if Caramel works with existing systems
instead of trying to replace Procore/Trimble.

Sources:

- Document Crunch construction contract review: https://www.documentcrunch.com/construction-contract-review
- Trimble acquisition announcement: https://news.trimble.com/2026-04-02-Trimble-to-Acquire-Document-Crunch-to-Add-AI-Powered-Risk-Management-and-Document-Compliance-to-Trimble-Construction-One-Project-Delivery-Ecosystem
- Procore Invoice Management: https://www.procore.com/invoice-management
- Field Materials + Procore: https://www.fieldmaterials.com/integrations/procore
- inBuild + Procore: https://www.inbuild.ai/integrations/procore

## Where Caramel Is Weak

### Ingestion

Iris.ai, Unstructured, LlamaIndex, Ironclad, Document Crunch, and others already ingest messy
documents. Caramel currently has no production-grade document parser/extractor for PDFs, tables,
scans, schedules, or invoice packets.

### Broad enterprise positioning

Iris.ai, Glean, Hebbia, and Microsoft-scale platforms already own language like "AI knowledge
foundation," "trusted enterprise AI," "knowledge graph," and "agentic workflows." Caramel should not
try to win this vocabulary war.

### Contract intelligence breadth

Icertis, Ironclad, Evisort/Workday, and Luminance already sell mature contract intelligence
platforms. Caramel cannot credibly compete as a full CLM system.

### Construction distribution

Procore and Trimble own construction workflow distribution. Trimble acquiring Document Crunch is a
sign that construction document intelligence is becoming embedded inside construction systems of
record.

## Where Caramel Can Still Win

### 1. Narrow operational wedge

Focus on invoice checking, payment approval, change-order authorization, retainage, unit rates, and
allowed/disallowed charges. Avoid broad "contract review."

### 2. Warrant objects, not just extracted fields

Competitors extract clauses, obligations, and metadata. Caramel should make each decisive rule a
warranted claim with status, source locator, entailment, version, dependencies, dirty/stale lifecycle,
and gate behavior.

### 3. Decision gates

The product should not only answer "what does the contract say?" It should decide whether an agent's
invoice approval/rejection is supported, unsupported, stale, disputed, or assumption-based.

### 4. Benchmark honesty

Construction invoice checking can be benchmarked with human answer keys:

- Was this line authorized?
- Was the unit rate correct?
- Was retainage correct?
- Was the change order approved?
- Was backup required and present?
- Did the agent cite the correct clause?

That is a much stronger customer-facing benchmark than an abstract literature-review demo.

### 5. Integration posture

Caramel should likely integrate with or sit beside Procore/Trimble-style systems rather than replace
them. The artifact could be a contract-rule audit layer that exports verdicts, flags, and cited
findings into existing invoice workflows.

## Revised Positioning

Avoid:

- "AI knowledge foundation"
- "trusted enterprise AI"
- "knowledge graph for regulated enterprises"
- "AI contract review"
- "RAG with citations"

Better:

- "Contract-rule warrant gate for invoice approval"
- "Cite-or-flag invoice checking"
- "Private contract rules agents must obey"
- "Audit layer for AI-assisted payment decisions"
- "Turns construction contracts into checkable invoice rules"

Possible concise line:

> Caramel turns private contract terms into source-backed rules that invoice-checking agents must
> cite or flag before approving payment.

## Practical Application Priority

The first benchmark should not be "read a contract and summarize risk." Document Crunch already does
that.

The first benchmark should be:

> Given an invoice, contract, schedule of values, change order log, and backup documents, determine
> which invoice lines are payable, disputed, or require human review, with cited contract-rule
> warrants for every decision.

This naturally tests:

- extraction;
- clause/rule normalization;
- amendment precedence;
- stale term suppression;
- route packet quality;
- agent decision quality;
- cite-or-flag;
- audit usefulness.

## Recommended Next Build

1. Create `demo/construction_invoice/`.
2. Add a redacted or synthetic-but-realistic contract packet:
   - subcontract;
   - schedule of values;
   - change order;
   - invoice;
   - backup docs;
   - amendment or stale term.
3. Write five human answer-key tasks.
4. Create 20-40 findings manually first.
5. Run:
   - vanilla agent;
   - prose/RAG baseline;
   - Caramel packet;
   - Caramel packet + gate.
6. Record exactly where competitors would likely stop:
   - clause extracted;
   - summary produced;
   - invoice field matched.
7. Show where Caramel goes further:
   - approval blocked because cited term is stale;
   - line disputed because no approved change order;
   - retainage calculation tied to amendment;
   - missing backup becomes visible assumption.

## Bottom Line

Iris.ai validates the market thesis: enterprises need structured, trusted, source-grounded knowledge
for AI agents. It also invalidates broad positioning: that space is already occupied.

Document Crunch/Trimble validates the construction-specific direction and also raises the bar.

Caramel's best chance is not to be a better generic knowledge foundation. It is to be the narrow,
auditable warrant gate for high-stakes operational decisions, starting with construction invoice
checking.
