<#
.SYNOPSIS
Runs one Ghidra post-script against the dsf-re DriverSF database, with strict low-compute guardrails.

.DESCRIPTION
Opens the pre-analyzed Driver.exe with -noanalysis, read-only unless -Save is passed.
Runs Ghidra at idle priority using the current processor affinity by default,
and caps JVM heap via GHIDRA_HEADLESS_MAXMEM (default 3G).
Enforces a single-process lock so concurrent Ghidra JVMs cannot run.

.EXAMPLE
.\ghidra\run-headless.ps1 -Script VerifyAnchors.java -ScriptArgs @('work\exports\anchors.json')
#>
[CmdletBinding(PositionalBinding = $false)]
param(
    [Parameter(Position = 0)] [string]$Script,
    [Parameter(ValueFromRemainingArguments)] [string[]]$ScriptArgs = @(),
    [string]$LogName,
    [switch]$Save,
    [string]$GhidraRoot = $env:GHIDRA_INSTALL_DIR,
    [string]$JavaHome = $env:JAVA_HOME,
    [string]$ProjectRoot = $env:DSF_GHIDRA_PROJECT,
    [string]$ProjectName = 'DriverSF',
    [string]$MaxMem = '3G',
    # Processor mask; defaults to the current process mask.
    [long]$Affinity = [Diagnostics.Process]::GetCurrentProcess().ProcessorAffinity.ToInt64()
)

$ErrorActionPreference = 'Stop'
$repo = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$scriptsDir = Join-Path $PSScriptRoot 'scripts'

if (-not $GhidraRoot -or -not $JavaHome -or -not $ProjectRoot) {
    throw 'Set GHIDRA_INSTALL_DIR, JAVA_HOME and DSF_GHIDRA_PROJECT or pass their directory parameters.'
}

# Guard against accidentally targeting the untouched baseline or forza DB
$resolvedProject = (Resolve-Path -LiteralPath $ProjectRoot).Path
if ($resolvedProject -match '(driversf-forza|dsf-re-baseline)$') {
    throw "Refusing to run against protected Ghidra project: $resolvedProject"
}

$headless = Join-Path $GhidraRoot 'support\analyzeHeadless.bat'
foreach ($path in $headless, (Join-Path $JavaHome 'bin\java.exe'), (Join-Path $resolvedProject "$ProjectName.gpr")) {
    if (-not (Test-Path -LiteralPath $path)) { throw "Not found: $path" }
}

if (-not $Script -and -not $Save) { throw 'Give a -Script, or -Save to persist upgrades.' }

# Single-JVM mutex via lock file
$logDir = Join-Path $repo 'out\ghidra'
New-Item -ItemType Directory -Force -Path $logDir | Out-Null
$lockPath = Join-Path $logDir 'ghidra.lock'
try {
    $lockStream = [IO.File]::Open($lockPath, [IO.FileMode]::OpenOrCreate, [IO.FileAccess]::ReadWrite, [IO.FileShare]::None)
} catch {
    throw "Another Ghidra headless process holds $lockPath. Concurrent Ghidra JVMs are forbidden."
}

if (-not $LogName) { $LogName = if ($Script) { [IO.Path]::GetFileNameWithoutExtension($Script) } else { 'save' } }
$log = Join-Path $logDir "$LogName.log"

$ghidraArgs = @($resolvedProject, $ProjectName, '-process', 'Driver.exe', '-noanalysis', '-scriptPath', $scriptsDir)
if (-not $Save) { $ghidraArgs += '-readOnly' }
if ($Script) {
    $ghidraArgs += '-postScript', $Script
    $ghidraArgs += @(foreach ($arg in $ScriptArgs) {
        if ($arg -match '^(out|work|research|symbols|bindings|types)[\\/]') { Join-Path $repo $arg } else { $arg }
    })
}

$self = [Diagnostics.Process]::GetCurrentProcess()
$savedPriority = $self.PriorityClass
$savedAffinity = $self.ProcessorAffinity
$savedMaxMem = $env:GHIDRA_HEADLESS_MAXMEM
$env:JAVA_HOME = $JavaHome
$env:GHIDRA_HEADLESS_MAXMEM = $MaxMem
$started = Get-Date
try {
    $self.ProcessorAffinity = [IntPtr]$Affinity
    $self.PriorityClass = 'Idle'
    & $headless @ghidraArgs *> $log
    $exit = $LASTEXITCODE
}
finally {
    $self.PriorityClass = $savedPriority
    $self.ProcessorAffinity = $savedAffinity
    $env:GHIDRA_HEADLESS_MAXMEM = $savedMaxMem
    $lockStream.Close()
    Remove-Item -LiteralPath $lockPath -ErrorAction SilentlyContinue
}
Write-Host ("{0} finished in {1:N0}s with exit code {2}; log: {3}" -f $LogName, ((Get-Date) - $started).TotalSeconds, $exit, $log)
exit $exit
