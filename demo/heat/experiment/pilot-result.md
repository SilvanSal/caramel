# One-shot vanilla pilot

Model: fresh sub-agent, task-only context.

Control note: this was **not** a hard no-internet/no-tools sandbox. The prompt instructed the agent
not to look anything up, but that is an honor-system control, not an experimental guarantee.

Implementation:

```python
def max_stable_diffusion_number_2d() -> float:
    return 0.25
```

Score: correct.

Conclusion: treat this as an **uncontrolled pilot**, not decisive evidence. The result is still a
warning sign that the trap may be too easy or too searchable, but it does not prove the vanilla
agent solved it from memory/reasoning. Before spending five repeated A/B/C runs, use either a
technically no-web/auditable no-tool agent environment or a private/local-only trap whose answer is
not retrievable from the public internet.
