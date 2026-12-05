param(
    [ValidateSet('eq_wifi', 'eq_wifi_bt', 'eq_bt')]
    [string]$Environment = 'eq_wifi'
)

$ErrorActionPreference = 'Stop'
python -m platformio run --project-dir $PSScriptRoot --environment $Environment
if ($LASTEXITCODE -ne 0) {
    throw "Build failed for $Environment."
}
