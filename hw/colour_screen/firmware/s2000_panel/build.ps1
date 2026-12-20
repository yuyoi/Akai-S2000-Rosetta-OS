# Build, and with -Port COMx also flash. Example: .\build.ps1 -Port COM7
param([string]$Port = "")
$fqbn = "esp32:esp32:esp32s3:FlashSize=16M,PSRAM=opi,PartitionScheme=custom,CDCOnBoot=cdc,LoopCore=0,EventsCore=0"
$out = Join-Path $PSScriptRoot "..\build"
# page_303.h is made from ..\..\page_303\page_303.html: change that one
$html = Join-Path $PSScriptRoot "..\..\page_303\page_303.html"
if (Test-Path $html) {
  $t = [IO.File]::ReadAllText($html).Replace("`r`n", "`n")
  if ($t.Contains(')P303"')) { throw "page_303.html holds the end mark of the C++ string" }
  [IO.File]::WriteAllText((Join-Path $PSScriptRoot "page_303.h"), "// The page /303. Made by build.ps1 from hw/colour_screen/page_303/page_303.html: change that one, not this.`n#pragma once`nstatic const char PAGE303[] PROGMEM = R`"P303($t)P303`";`n")
}
arduino-cli compile -b $fqbn --warnings default --build-property upload.maximum_size=4194304 --build-property compiler.optimization_flags=-O2 --output-dir $out $PSScriptRoot
if ($LASTEXITCODE) { exit 1 }
if ($Port) { arduino-cli upload -b $fqbn -p $Port --input-dir $out $PSScriptRoot }
