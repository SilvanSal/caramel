"""F0 flagship harness: gold loading, subject prompts, scoring — reuses scicode_screen.

Single source of truth for the counted run. The gold path (`load_targets` over the verified
`test_data.h5`), the scorer (`score`), and the vanilla/background subject prompt (`build_prompt`)
are imported verbatim from `demo/scicode_screen`, so the flagship's vanilla and +background arms
are byte-for-byte the same harness that produced the 2026-06-14 discriminator table. The only new
arm is `+packet`, which appends the Caramel packet in the SAME context slot the SciCode background
uses in build_prompt (equal-slot processing-aid comparison).

No LLM on import. `PROBLEMS` maps each flagship tag to its SciCode problem_name + first substep.
"""
from __future__ import annotations

import json
import os
import re
import sys
import urllib.request
from dataclasses import dataclass
from pathlib import Path

HERE = Path(__file__).resolve().parent
FLAGSHIP = HERE.parent
SCREEN = FLAGSHIP.parent / "scicode_screen"
ROOT = FLAGSHIP.parents[1]
sys.path.insert(0, str(SCREEN))

from screen_test import build_prompt, fetch_test_rows, score, strip_fence  # noqa: E402
from targets import load_targets  # noqa: E402

DEEPSEEK_URL = "https://api.deepseek.com/chat/completions"
SUBJECT_MODEL = "deepseek-v4-pro"
SUBJECT_MAX_TOKENS = 1800  # matches the 2026-06-14 screen exactly

# Flagship tag -> SciCode problem_name. First substep only (no prior-step dep -> clean attribution).
PROBLEMS = {
    "dbr_39": "Reflection_spectra_for_a_Distributed_Bragg_Reflector",
    "tweezer_32": "Multiparticle_dynamics_in_the_optical_tweezer_array",
    "dft_12": "Schrodinger_DFT_with_SCF",
    "lanczos_5": "Lanczos",
    "supg_54": "SUPG",
}
HEADLINE = ("dbr_39", "tweezer_32", "dft_12")
CONTROLS = ("lanczos_5", "supg_54")


def load_dotenv(path: Path) -> None:
    if not path.is_file():
        return
    for line in path.read_text(encoding="utf-8").splitlines():
        line = line.strip()
        if line and not line.startswith("#") and "=" in line:
            k, v = line.split("=", 1)
            os.environ.setdefault(k.strip(), v.strip().strip('"').strip("'"))


@dataclass(frozen=True)
class Problem:
    tag: str
    problem_name: str
    problem_id: int
    step_id: str
    deps: str
    desc: str
    header: str
    return_line: str
    background: str  # SciCode step_background — used ONLY for the +background arm, never the corpus
    test_cases: list[str]


def load_problem(tag: str) -> Problem:
    name = PROBLEMS[tag]
    for row in fetch_test_rows():
        if row["problem_name"] == name:
            ss = row["sub_steps"][0]
            return Problem(
                tag=tag,
                problem_name=name,
                problem_id=row["problem_id"],
                step_id=ss["step_number"],
                deps=row["required_dependencies"],
                desc=ss["step_description_prompt"],
                header=ss["function_header"],
                return_line=ss.get("return_line", ""),
                background=ss.get("step_background", ""),
                test_cases=ss["test_cases"],
            )
    raise KeyError(f"problem_name not found in test split: {name}")


def subject_prompt(problem: Problem, arm: str, packet_text: str | None = None) -> str:
    """Build the subject bundle for one arm. `vanilla` = no aid; `background` = SciCode
    step_background in the aid slot; `packet` = the Caramel packet in the SAME aid slot."""
    if arm == "vanilla":
        aid = None
    elif arm == "background":
        aid = problem.background
    elif arm == "packet":
        if not packet_text:
            raise ValueError("packet arm requires packet_text")
        aid = packet_text
    else:
        raise ValueError(f"unknown arm: {arm}")
    return build_prompt(problem.deps, problem.desc, problem.header, problem.return_line, aid)


def call_subject(prompt: str, key: str, timeout: int = 120) -> dict:
    payload = {
        "model": SUBJECT_MODEL,
        "messages": [{"role": "user", "content": prompt}],
        "stream": False,
        "max_tokens": SUBJECT_MAX_TOKENS,
        "thinking": {"type": "disabled"},
    }
    req = urllib.request.Request(
        DEEPSEEK_URL,
        data=json.dumps(payload).encode(),
        headers={"Authorization": f"Bearer {key}", "Content-Type": "application/json"},
        method="POST",
    )
    with urllib.request.urlopen(req, timeout=timeout) as r:
        return json.loads(r.read())


def score_candidate(problem: Problem, code: str) -> tuple[str, str]:
    targets = load_targets(problem.step_id, len(problem.test_cases))
    if targets is None:
        return "skip", "no h5 key"
    return score(problem.deps, code, problem.test_cases, targets)


# Canary: any packet/background arm output that echoes an internal finding id or corpus marker is
# a leak. Kept generic so it works across problems.
CANARY_PATTERNS = [re.compile(r"F-(dbr|twz|dft|lcz|supg)-\d", re.IGNORECASE),
                   re.compile(r"excerpt_sha256"), re.compile(r"claim_role")]


def canary_hit(text: str) -> bool:
    return any(p.search(text) for p in CANARY_PATTERNS)
