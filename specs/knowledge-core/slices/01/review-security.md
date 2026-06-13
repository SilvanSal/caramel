# Security Review — Slice S01

_Reviewer: Security-Reviewer subagent_
_Date: 2026-06-13_
_Diff scope: d2dd421..0046a8a_
_Verdict: **pass**_

---

## Scope

S01 adds the FINDINGS-SPEC v0.2 pydantic models (`src/caramel/model.py`) and two test
files (`tests/test_model.py`, `tests/test_parse.py`) plus a fixture
(`tests/fixtures/F-valid-v02.md`). The primary trust boundary is YAML frontmatter
deserialization: untrusted `.md` files from the user's filesystem are parsed via
`python-frontmatter` into `Finding` pydantic objects.

---

## Findings

### 1. YAML deserialization — safe loader confirmed (low / informational)

**Severity:** low (no exploitable issue; informational record only)

**Diff location:** `tests/test_parse.py` lines 1–91; indirectly `python-frontmatter`
1.3.0 runtime.

**Analysis:** Both call sites in the diff —

```python
post = frontmatter.loads(yaml_text)   # test_parse.py:784
post = frontmatter.load(str(fixture_path))  # test_parse.py:795
```

delegate to `YAMLHandler.load()` in python-frontmatter 1.3.0, whose implementation is:

```python
def load(self, fm: str, **kwargs):
    kwargs.setdefault("Loader", SafeLoader)
    return yaml.load(fm, **kwargs)
```

`SafeLoader` is set as the default, making this functionally equivalent to
`yaml.safe_load()`. No arbitrary Python object tags (`!!python/object`) can execute.

**Residual note:** The `**kwargs` pass-through means a future call site _could_ supply
`Loader=yaml.FullLoader` and re-open the unsafe path. No such override appears anywhere
in the diff. This is a code-pattern risk for future slices, not a current vulnerability.

**Recommendation:** Document in `best-practices.md` that `frontmatter.load/loads` must
never be called with a `Loader` kwarg override.

---

### 2. No `yaml.load` called directly — confirmed (pass)

**Severity:** n/a

**Diff location:** `src/caramel/model.py`, `tests/test_model.py`, `tests/test_parse.py`

No call to bare `yaml.load()` or `yaml.unsafe_load()` exists anywhere in the diff.
All YAML parsing goes through `python-frontmatter` with the safe-loader default
confirmed above.

---

### 3. Dependency CVE status at pinned versions (pass)

**Severity:** n/a

Versions resolved in `uv.lock`:

| Package | Pinned version | CVE status |
|---|---|---|
| pyyaml | 6.0.3 | No known CVEs at this version (latest; patched series) |
| python-frontmatter | 1.3.0 | No known CVEs (Snyk lists 1.3.0 as latest non-vulnerable) |
| pydantic | 2.13.4 | No known CVEs at this version (CVE-2026-25580 affects pydantic-ai, not pydantic core) |
| pydantic-core | 2.46.4 | No known CVEs |

---

### 4. Input validation at the trust boundary (pass)

**Severity:** n/a

**Diff location:** `src/caramel/model.py` lines 104–358; `tests/test_parse.py`

All values parsed from YAML frontmatter flow immediately into Pydantic models with strict
`str, Enum` typed fields. Unknown enum values raise `ValidationError` before any value
reaches application logic. The `model_config = ConfigDict(use_enum_values=False)` setting
preserves enum identity (correct). Cross-field Level-1 rules in `_check_level1_rules`
run as a `model_validator(mode="after")`, so they fire only on fully-validated data.

No raw YAML dict values are used outside of Pydantic construction in the diff.

---

### 5. Secrets / credentials committed (pass)

**Severity:** n/a

No API keys, tokens, passwords, or credentials appear anywhere in the diff. The fixture
file `tests/fixtures/F-valid-v02.md` contains only synthetic domain-neutral test data.

---

### 6. Injection surfaces (pass)

**Severity:** n/a

The diff introduces no shell invocations, no SQL, no template rendering, and no network
calls. All computed values are passed to Pydantic constructors or used in boolean
comparisons. No injection surface is present.

---

### 7. Logging of sensitive data (pass)

**Severity:** n/a

The diff adds no logging statements. Error messages in `_check_level1_rules` use
string literals only (no interpolation of user-supplied field values beyond enum names
that have already been validated against a fixed allowlist).

---

## Summary

All checks pass. The one low-severity note (kwargs pass-through in `python-frontmatter`)
is a forward-looking pattern risk, not an exploitable issue in this diff. No blocking
issues were found.

| Check | Result |
|---|---|
| yaml.safe_load / SafeLoader used | pass |
| No bare yaml.load / yaml.unsafe_load | pass |
| No python-frontmatter arbitrary-tag execution path | pass |
| Dependency CVEs at pinned versions | pass |
| Input validation at trust boundary | pass |
| No secrets / credentials committed | pass |
| No injection surfaces | pass |
| No sensitive data logging | pass |

**Verdict: pass**
