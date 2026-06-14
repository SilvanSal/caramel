param(
    [Parameter(Mandatory=$true)]
    [ValidateSet("A", "B1", "B2", "C")]
    [string]$Arm,

    [Parameter(Mandatory=$true)]
    [string]$RunId,

    [string]$Candidate = "meels_private",
    [ValidateSet("deepseek", "openai")]
    [string]$Provider = "deepseek",
    [string]$Model = "deepseek-v4-pro",
    [ValidateSet("same-source", "legacy-packet-only")]
    [string]$BundleMode = "same-source"
)

$ErrorActionPreference = "Stop"
$ScriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$Root = Resolve-Path (Join-Path $ScriptDir "..\..")
$Python = Join-Path $Root ".venv\Scripts\python.exe"
$Runner = Join-Path $ScriptDir "subject_api_runner.py"

if (-not (Test-Path $Python)) {
    throw "Could not find venv Python at $Python. Run this from the caramel project checkout with .venv installed."
}

& $Python $Runner $Candidate $Arm $RunId --provider $Provider --model $Model --bundle-mode $BundleMode
