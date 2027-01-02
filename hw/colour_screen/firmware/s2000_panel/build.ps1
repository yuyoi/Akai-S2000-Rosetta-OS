# Build, and with -Port COMx also flash. Example: .\build.ps1 -Port COM7
# -Headless: no colour screen, the S2000 keeps its own one, and a light outside (led.h)
param([string]$Port = "", [switch]$Headless)
$fqbn = "esp32:esp32:esp32s3:FlashSize=16M,PSRAM=opi,PartitionScheme=custom,CDCOnBoot=cdc,LoopCore=0,EventsCore=0"
$out = Join-Path $PSScriptRoot $(if ($Headless) { "..\build_headless" } else { "..\build" })
$flags = if ($Headless) { "-DHEADLESS=1" } else { "-DHEADLESS=0" }
# page_303.h is made from ..\..\page_303\page_303.html: change that one
$html = Join-Path $PSScriptRoot "..\..\page_303\page_303.html"
if (Test-Path $html) {
  $t = [IO.File]::ReadAllText($html).Replace("`r`n", "`n")
  if ($t.Contains(')P303"')) { throw "page_303.html holds the end mark of the C++ string" }
  [IO.File]::WriteAllText((Join-Path $PSScriptRoot "page_303.h"), "// The page /303. Made by build.ps1 from hw/colour_screen/page_303/page_303.html: change that one, not this.`n#pragma once`nstatic const char PAGE303[] PROGMEM = R`"P303($t)P303`";`n")
}
# drums.h is made from ..\..\page_drums\page_drums.html the same way
$html = Join-Path $PSScriptRoot "..\..\page_drums\page_drums.html"
if (Test-Path $html) {
  $t = [IO.File]::ReadAllText($html).Replace("`r`n", "`n")
  if ($t.Contains(')PDRUM"')) { throw "page_drums.html holds the end mark of the C++ string" }
  [IO.File]::WriteAllText((Join-Path $PSScriptRoot "drums.h"), "// The page /drums. Made by build.ps1 from hw/colour_screen/page_drums/page_drums.html: change that one, not this.`n#pragma once`nstatic const char PAGEDRUMS[] PROGMEM = R`"PDRUM($t)PDRUM`";`n")
}
# scope.h is made from ..\..\page_scope\page_scope.html the same way
$html = Join-Path $PSScriptRoot "..\..\page_scope\page_scope.html"
if (Test-Path $html) {
  $t = [IO.File]::ReadAllText($html).Replace("`r`n", "`n")
  if ($t.Contains(')PSCOP"')) { throw "page_scope.html holds the end mark of the C++ string" }
  [IO.File]::WriteAllText((Join-Path $PSScriptRoot "scope.h"), "// The page /scope. Made by build.ps1 from hw/colour_screen/page_scope/page_scope.html: change that one, not this.`n#pragma once`nstatic const char PAGESCOPE[] PROGMEM = R`"PSCOP($t)PSCOP`";`n")
}
# mods.h is made from ..\..\page_mods\page_mods.html the same way
$html = Join-Path $PSScriptRoot "..\..\page_mods\page_mods.html"
if (Test-Path $html) {
  $t = [IO.File]::ReadAllText($html).Replace("`r`n", "`n")
  if ($t.Contains(')PMODS"')) { throw "page_mods.html holds the end mark of the C++ string" }
  [IO.File]::WriteAllText((Join-Path $PSScriptRoot "mods.h"), "// The page /mods. Made by build.ps1 from hw/colour_screen/page_mods/page_mods.html: change that one, not this.`n#pragma once`nstatic const char PAGEMODS[] PROGMEM = R`"PMODS($t)PMODS`";`n")
}
# analog.h is made from ..\..\page_analog\page_analog.html the same way
$html = Join-Path $PSScriptRoot "..\..\page_analog\page_analog.html"
if (Test-Path $html) {
  $t = [IO.File]::ReadAllText($html).Replace("`r`n", "`n")
  if ($t.Contains(')PANLG"')) { throw "page_analog.html holds the end mark of the C++ string" }
  [IO.File]::WriteAllText((Join-Path $PSScriptRoot "analog.h"), "// The page /analog. Made by build.ps1 from hw/colour_screen/page_analog/page_analog.html: change that one, not this.`n#pragma once`nstatic const char PAGEANALOG[] PROGMEM = R`"PANLG($t)PANLG`";`n")
}
# web_es5.h: every page as the panel serves it, turned into old-browser JavaScript + CSS (web/oldweb.js, needs node + TypeScript)
$conv = Join-Path $PSScriptRoot "..\web\oldweb.js"
if (Get-Command node -ErrorAction SilentlyContinue) { node $conv; if ($LASTEXITCODE) { throw "web/oldweb.js found a problem in a page (see above)" } }
else { Write-Warning "no node: web_es5.h is NOT remade, the panel gets the pages as they were when it was last made" }
arduino-cli compile -b $fqbn --warnings default --build-property upload.maximum_size=4194304 --build-property compiler.optimization_flags=-O2 --build-property "compiler.cpp.extra_flags=$flags" --output-dir $out $PSScriptRoot
if ($LASTEXITCODE) { exit 1 }
if ($Port) { arduino-cli upload -b $fqbn -p $Port --input-dir $out $PSScriptRoot }
