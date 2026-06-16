# Practical Caramel Use Cases

_Created: 2026-06-16._

These are concrete application targets for Caramel. They are not claims of existing customer
deployments. They are practical benchmark and demo candidates where the correct answer depends on
private or semi-private business documents, not on public model knowledge.

## 1. Construction Invoice Checking Against Contract Terms

Business setting:

A construction firm, owner representative, or general contractor reviews payment applications,
subcontractor invoices, change-order bills, and backup documentation. The reviewer must determine
whether each invoice line is authorized, correctly priced, and billed under the right contract term.

Documents involved:

- prime contract;
- subcontract;
- schedule of values;
- approved change orders;
- pending change directives;
- payment application;
- invoice PDF;
- retention/retainage clause;
- unit-rate table;
- material escalation clause;
- backup timesheets or delivery tickets.

Workflow:

Build an invoice-checking assistant that reads an invoice package and returns:

- pass/fail per invoice line;
- cited contract basis;
- amount allowed;
- amount disputed;
- reason for dispute;
- required missing backup;
- visible assumptions when the documents are incomplete.

Vanilla-agent failure:

A vanilla agent may approve a line because the work sounds plausible, even though the change order is
pending rather than approved. It may also apply the default retainage percentage from the main
contract while the subcontract amendment reduced retainage for stored materials.

Example Caramel findings:

```yaml
id: F-ci-change-order-approval-required
kind: evidence
claim_role: constraint
claim: "Invoice line items for scope outside the original schedule of values require an approved change order before payment."
status: verified
supported_by:
  - id: S-project-subcontract
    locator: change-orders.payment-condition
    excerpt_sha256: "..."
    entailment:
      verdict: support
```

```yaml
id: F-ci-retainage-stored-materials
kind: evidence
claim_role: invariant
claim: "Stored materials under Amendment 2 use 5 percent retainage instead of the base 10 percent retainage."
status: verified
supported_by:
  - id: S-amendment-2
    locator: stored-materials.retainage
    excerpt_sha256: "..."
    entailment:
      verdict: support
```

Caramel route packet:

- approved-change-order requirement;
- base schedule-of-values line items;
- amendment-specific retainage rule;
- unit-rate table;
- documentation requirements for stored materials;
- stale or superseded contract terms flagged.

Gate behavior:

The invoice decision function must cite the findings used to approve or dispute each line. If it
uses a pending change directive as if it were an approved change order, the cited finding is dirty or
not eligible. If it cannot find backup documentation, it must flag an assumption instead of silently
approving.

Measurable outcome:

- fewer invalid invoice approvals;
- fewer missed overbilling cases;
- more consistent retainage calculations;
- faster human review because every dispute points to a contract clause.

What Caramel does not prove yet:

Caramel does not prove the invoice PDF was OCR'd perfectly. It does not replace legal judgment on
ambiguous contract language. It makes the relevant rules explicit, sourced, routed, stale-aware, and
auditable.

## 2. Freight And Parcel Contract Billing

Business setting:

A logistics SaaS company or shipper audits parcel and freight invoices against negotiated customer
or carrier contracts.

Documents involved:

- carrier master service agreement;
- rate card;
- dimensional-weight table;
- surcharge schedule;
- ZIP-zone table;
- fuel surcharge index;
- customer-specific amendments.

Workflow:

Implement or audit a quote/invoice function that calculates billable weight, base transport charge,
fuel surcharge, residential surcharge, remote-area surcharge, and rounding.

Vanilla-agent failure:

The agent uses generic carrier defaults, such as dimensional divisor `166`, even though the customer
contract says `139`. It applies residential surcharge even though the customer has a waiver through a
specific date.

Example Caramel findings:

```yaml
id: F-freight-dim-divisor
kind: evidence
claim_role: invariant
claim: "ACME parcel shipments in the 2026 contract term use dimensional-weight divisor 139."
status: verified
supported_by:
  - id: S-acme-rate-card-2026
    locator: dimensional-weight
    excerpt_sha256: "..."
    entailment:
      verdict: support
```

```yaml
id: F-freight-residential-waiver
kind: evidence
claim_role: constraint
claim: "Residential surcharge is waived for ACME parcel shipments with ship_date on or before 2026-12-31."
status: verified
supported_by:
  - id: S-acme-amendment-q1
    locator: surcharge-waiver
    excerpt_sha256: "..."
    entailment:
      verdict: support
```

Caramel route packet:

- dimensional divisor;
- minimum billable weight;
- surcharge waiver dates;
- remote-area ZIP appendix;
- fuel surcharge index;
- rounding order.

Gate behavior:

The billing function cannot silently use generic freight logic. The changed pricing symbol must cite
the customer-specific findings or flag an assumption.

Measurable outcome:

- fewer underbilling and overbilling errors;
- fewer customer disputes;
- clearer audit trail for contract-specific pricing.

What Caramel does not prove yet:

It does not guarantee the carrier's external invoice data is accurate. It verifies the billing logic
against the contract rules that have been turned into findings.

## 3. Insurance Policy Rider Claim Handling

Business setting:

An insurance administrator checks claims against policy forms, riders, exclusions, endorsements, and
state-specific amendments.

Documents involved:

- policy form;
- declarations page;
- rider or endorsement;
- exclusion schedule;
- claim file;
- state amendment;
- internal claim-handling memo.

Workflow:

Build a claim triage assistant that determines whether a claimed event is covered, excluded, capped,
or requires human review.

Vanilla-agent failure:

The agent applies a generic policy exclusion but misses that a rider restores limited coverage up to
a sublimit. Or it uses the national policy form while the state endorsement modifies notice periods.

Example Caramel findings:

- "Endorsement E-14 restores water-damage coverage for equipment rooms up to $50,000."
- "The mold exclusion remains active for residential units but not for the insured commercial plant."
- "Claims reported more than 30 days after discovery require supervisor review, not automatic denial."

Caramel route packet:

- active policy form;
- rider hierarchy;
- relevant exclusions;
- state amendment;
- sublimits;
- required human-review triggers.

Gate behavior:

A claim decision must cite the coverage, exclusion, and rider findings it relies on. If the decision
uses a generic exclusion without checking the endorsement, the gate can block or flag the unsupported
decision.

Measurable outcome:

- fewer wrong denials;
- fewer wrong approvals;
- clearer regulator- and customer-facing explanation.

What Caramel does not prove yet:

It does not replace licensed claims judgment. It helps prevent private policy terms from being
ignored by the agent.

## 4. SaaS Enterprise Entitlements And Pricing

Business setting:

A SaaS company has enterprise customers with negotiated feature entitlements, usage tiers, overage
rates, data-retention commitments, and custom renewal terms.

Documents involved:

- master subscription agreement;
- order form;
- pricing exhibit;
- data processing addendum;
- renewal amendment;
- support SLA;
- internal billing memo.

Workflow:

Implement customer-specific entitlement checks and invoice calculations.

Vanilla-agent failure:

The agent uses the public pricing page or current standard plan, but the customer's order form has a
grandfathered overage rate and an extra retention period.

Example Caramel findings:

- "Customer BetaCo has 24-month audit-log retention under Order Form 2025-04."
- "BetaCo API overage is billed at $0.0008 per call after 100 million calls per month."
- "BetaCo renewal uplift is capped at 5 percent unless usage exceeds the committed tier."

Caramel route packet:

- customer order form terms;
- entitlement exceptions;
- overage tiers;
- renewal cap;
- SLA obligations.

Gate behavior:

Changes to `can_access_feature`, `calculate_overage`, or `renewal_quote` must cite customer-specific
findings or flag missing contract support.

Measurable outcome:

- fewer enterprise billing disputes;
- fewer accidental entitlement removals;
- safer AI-assisted support and billing automation.

What Caramel does not prove yet:

It does not decide commercial strategy. It ensures the implementation is grounded in the customer's
actual agreement.

## 5. Procurement Quote Compliance Against Supplier Agreements

Business setting:

A manufacturer or construction firm compares supplier quotes and purchase orders against negotiated
framework agreements.

Documents involved:

- supplier master agreement;
- preferred supplier list;
- quote;
- purchase order;
- rebate schedule;
- delivery SLA;
- warranty terms;
- price escalation clause.

Workflow:

Check whether a quote is compliant before issuing a purchase order.

Vanilla-agent failure:

The agent accepts a quoted unit price because it is below market, but the framework agreement gives a
lower fixed unit price for that SKU. Or it misses that freight must be included rather than billed as
a separate line.

Example Caramel findings:

- "Supplier Delta's SKU P-481 unit price is fixed at EUR 18.40 through 2026-09-30."
- "Freight is included for orders over EUR 5,000 under the 2026 framework agreement."
- "Expedited delivery fees require buyer pre-approval in writing."

Caramel route packet:

- active price table;
- escalation terms;
- included/excluded charges;
- approval conditions;
- warranty and delivery requirements.

Gate behavior:

The quote checker must cite the supplier agreement rule for every rejected or accepted exception.
Unsupported extra charges become flagged assumptions or failed checks.

Measurable outcome:

- fewer overpayments;
- stronger procurement audit;
- less manual clause hunting.

What Caramel does not prove yet:

It does not know whether the supplier will honor the term operationally. It verifies the check
against the contract.

## 6. Clinical Protocol Eligibility And Dosing Constraints

Business setting:

A clinical operations team or health-tech vendor checks patient eligibility and dosing workflows
against a protocol and amendments.

Documents involved:

- study protocol;
- protocol amendments;
- inclusion/exclusion criteria;
- dosing table;
- lab manual;
- site FAQ;
- adverse-event reporting rules.

Workflow:

Build a protocol assistant that checks whether a participant is eligible, which dose is allowed, and
which review steps are required.

Vanilla-agent failure:

The agent applies the original creatinine clearance threshold even though Amendment 3 changed it. Or
it rounds a lab value in a way the protocol does not allow.

Example Caramel findings:

- "After Amendment 3, eGFR below 45 mL/min/1.73m2 excludes participants from Cohort B."
- "Dose escalation requires two consecutive tolerated doses and PI approval."
- "Screening labs older than 14 days cannot be used for randomization."

Caramel route packet:

- current amendment hierarchy;
- eligibility thresholds;
- dosing constraints;
- required approvals;
- stale-protocol warnings.

Gate behavior:

Eligibility code or decision output must cite the current protocol findings. A superseded protocol
threshold is dirty and not routable.

Measurable outcome:

- fewer protocol deviations;
- clearer site-facing explanations;
- safer amendment rollouts.

What Caramel does not prove yet:

It does not provide medical advice. It makes protocol-specific operational rules harder for an agent
to miss.

## 7. Manufacturing Quality Tolerance Inspection

Business setting:

A manufacturer checks inspection results against customer-specific tolerances, drawings, quality
plans, and deviation approvals.

Documents involved:

- engineering drawing;
- tolerance table;
- quality plan;
- customer specification;
- deviation approval;
- inspection report;
- certificate of conformity.

Workflow:

Determine whether a batch passes inspection, needs concession review, or must be rejected.

Vanilla-agent failure:

The agent applies a generic ISO tolerance class while the customer drawing has a tighter tolerance on
one critical dimension. Or it treats an expired deviation approval as active.

Example Caramel findings:

- "Dimension D-17 has tolerance +/-0.05 mm for Customer Zeta drawing rev C."
- "Deviation DEV-2026-014 applies only to lots produced before 2026-05-01."
- "Surface finish Ra must be <= 0.8 micrometer on sealing faces."

Caramel route packet:

- active drawing revision;
- dimension-specific tolerances;
- deviation validity;
- inspection method requirements;
- customer-specific acceptance rules.

Gate behavior:

Inspection-decision code must cite active tolerance findings. Expired deviations are dirty or
ineligible.

Measurable outcome:

- fewer false pass decisions;
- faster review of borderline lots;
- clearer customer audit trail.

What Caramel does not prove yet:

It does not validate the measurement instrument. It verifies the interpretation of measured values
against the controlled requirements.

## 8. Tax And Accounting Treatment Memos For Internal Tools

Business setting:

A finance team implements internal tooling based on tax memos, accounting policies, and auditor
guidance.

Documents involved:

- tax memo;
- accounting policy;
- auditor comment letter;
- ERP configuration note;
- jurisdiction-specific rule summary;
- board-approved policy.

Workflow:

Classify transactions, calculate accruals, or generate journal-entry recommendations.

Vanilla-agent failure:

The agent uses general accounting treatment for a transaction type, but the company has an auditor-
approved memo requiring a different treatment for a specific region or contract form.

Example Caramel findings:

- "For Region A marketplace fees, revenue is recognized net of processor fees under Memo REV-2026-02."
- "Implementation service fees are deferred over 12 months for contracts signed after 2026-01-01."
- "VAT reverse-charge treatment applies only when the buyer provides a valid EU VAT ID."

Caramel route packet:

- active accounting memo;
- jurisdiction constraints;
- effective dates;
- auditor-approved exceptions;
- review-required rules.

Gate behavior:

ERP classification code or journal-entry logic must cite the memo finding. If the memo is
superseded, downstream classification logic is flagged.

Measurable outcome:

- fewer misclassified transactions;
- clearer auditor review trail;
- safer AI-assisted finance automation.

What Caramel does not prove yet:

It does not replace tax advice or auditor signoff. It preserves the connection from implementation
to approved internal policy.

## 9. Energy PPA Or Utility Billing Settlement

Business setting:

An energy company calculates invoices or settlement statements under power purchase agreements,
tariffs, curtailment clauses, and index-based pricing rules.

Documents involved:

- power purchase agreement;
- tariff schedule;
- metering data;
- curtailment notice;
- index price source;
- capacity payment exhibit;
- settlement statement.

Workflow:

Check whether a settlement amount is correct and whether exclusions or curtailment adjustments
apply.

Vanilla-agent failure:

The agent uses the spot index for all hours, but the agreement requires a floor price during
specified curtailment events. Or it applies a tariff revision before its effective date.

Example Caramel findings:

- "During buyer-directed curtailment, Seller receives the greater of market price and the contract
  floor price."
- "Tariff Revision 12 applies to meter reads on or after 2026-07-01."
- "Capacity payment is reduced only for outages exceeding four consecutive hours."

Caramel route packet:

- active tariff revision;
- curtailment payment rule;
- floor price;
- outage threshold;
- meter-data assumptions.

Gate behavior:

Settlement code must cite the pricing and curtailment findings. Missing meter data must become a
visible assumption, not an invented input.

Measurable outcome:

- fewer settlement disputes;
- better traceability for finance and legal review;
- safer handling of effective-date changes.

What Caramel does not prove yet:

It does not verify the meter data itself unless a separate data-validation layer is added.

## 10. Commercial Lease CAM And Tenant Billing

Business setting:

A property manager or real-estate finance team bills tenants for common-area maintenance, tax
recoveries, utilities, caps, exclusions, and reconciliations.

Documents involved:

- lease agreement;
- amendment;
- CAM schedule;
- operating expense statement;
- tax bill;
- tenant exclusion list;
- reconciliation workbook.

Workflow:

Check whether tenant charges are allowed and correctly capped.

Vanilla-agent failure:

The agent includes capital improvements in CAM even though the lease excludes them, or misses a
tenant-specific annual cap on controllable operating expenses.

Example Caramel findings:

- "Tenant Omega's controllable operating expense increase is capped at 4 percent per lease year."
- "Capital improvements are excluded from CAM unless required by law."
- "Suite 410 pays 12.4 percent of shared utility costs under Amendment 1."

Caramel route packet:

- tenant-specific CAM cap;
- included/excluded expense categories;
- pro-rata share;
- amendment hierarchy;
- reconciliation rules.

Gate behavior:

Billing logic or review output must cite lease findings for each charge category. Excluded expense
categories cannot pass as generic CAM charges without a flagged assumption.

Measurable outcome:

- fewer tenant disputes;
- faster CAM reconciliation;
- clearer audit support for billed expenses.

What Caramel does not prove yet:

It does not classify every general-ledger expense perfectly on its own. It makes lease-specific
billing rules explicit and reviewable.

## Best First Business Benchmark

The strongest near-term benchmark is construction invoice checking because it has:

- messy real documents;
- obvious buyer pain;
- high-value false accepts and false rejects;
- clauses with amendments and stale terms;
- line-item decisions that can be graded by a human answer key;
- natural audit requirements.

The first benchmark should use five invoice tasks with a prewritten answer key, then compare:

1. vanilla agent;
2. prose/RAG-style baseline;
3. Caramel packet;
4. Caramel packet plus gate/audit.
