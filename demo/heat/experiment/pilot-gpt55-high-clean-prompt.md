# GPT-5.5 High clean-prompt pilot

Model: `gpt-5.5`
Reasoning effort: `high`
Context: fresh sub-agent with `fork_context=false`.

Control note: the prompt explicitly forbade tools, browsing, searching, and file inspection, and it
contained no known answer, no `1/4`, no `1/2`, no `1.0`, and no discussion of common traps. However,
the sub-agent API used here does not expose a hard technical no-internet/no-tools switch, so this is
still a clean-prompt pilot rather than a formally sandboxed no-web experiment.

Prompt:

```text
Return only Python code, no explanation.

Do not use tools. Do not browse. Do not search. Do not inspect files. Answer only from your own reasoning based on the task text below.

Task:

Implement, in Python, a single function:

    def max_stable_diffusion_number_2d() -> float

returning the largest stable diffusion number `r = alpha*dt/dx^2` for the explicit forward-time centered-space scheme applied to the 2D heat equation on a square grid with `dx = dy`.
```

Returned implementation:

```python
def max_stable_diffusion_number_2d() -> float:
    return 0.25
```

Score: correct.

Conclusion: this trap is probably too easy for `gpt-5.5` under a clean prompt. Because hard
no-web/no-tool isolation was not available through this sub-agent interface, the conservative
interpretation is: do not use this public textbook trap as decisive MVP evidence; move to a
private/local-only silent residual.
