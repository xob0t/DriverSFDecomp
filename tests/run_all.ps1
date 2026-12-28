<#
.SYNOPSIS
Runs all zero-cost offline verification checks for dsf-re.
.PARAMETER PythonJobs
Run one or two independent offline Python suites at a time (default 2).
#>
param(
    [ValidateSet(1, 2)]
    [int]$PythonJobs = 2
)
$ErrorActionPreference = 'Stop'
$repo = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
Push-Location $repo
try {
    Write-Host "=== 1. Knowledge Base Schema & Integrity Validator ==="
    python tests\validate_db.py
    if ($LASTEXITCODE -ne 0) { throw "validate_db.py failed with $LASTEXITCODE" }

    Write-Host "=== 2. C11 Header Layout static_asserts & Leaf Function Tests ==="
    New-Item -ItemType Directory -Force -Path 'work' | Out-Null
    gcc -std=c11 -Wall -Wextra -Werror -Itypes\include tests\test_headers.c -o work\test_headers.exe
    if ($LASTEXITCODE -ne 0) { throw "gcc test_headers compilation failed with $LASTEXITCODE" }
    & .\work\test_headers.exe
    if ($LASTEXITCODE -ne 0) { throw "test_headers.exe failed with $LASTEXITCODE" }

    Write-Host "=== 3. Standalone C11 Reconstruction Unit Tests ==="
    gcc -std=c11 -Wall -Wextra -Werror -Itypes\include -Isrc `
        src\dsf_zap.c src\dsf_replay.c src\dsf_profile.c src\dsf_lua_reflection.c `
        src\dsf_scheduler.c src\dsf_vehicle.c src\dsf_felony.c src\dsf_ai_bt.c src\dsf_engine_core.c src\dsf_codecs.c `
        tests\test_reconstructions.c -lm -o work\test_reconstructions.exe
    if ($LASTEXITCODE -ne 0) { throw "gcc test_reconstructions compilation failed with $LASTEXITCODE" }
    & .\work\test_reconstructions.exe
    if ($LASTEXITCODE -ne 0) { throw "test_reconstructions.exe failed with $LASTEXITCODE" }

    python tests\run_offline.py --jobs $PythonJobs
    if ($LASTEXITCODE -ne 0) { throw "Offline Python suites failed with $LASTEXITCODE" }

    Write-Host "ALL OFFLINE VERIFICATION CHECKS PASSED."
}
finally {
    Pop-Location
}
