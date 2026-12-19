# Build, and with -Port COMx also flash. Example: .\build.ps1 -Port COM7
param([string]$Port = "")
$fqbn = "esp32:esp32:esp32s3:FlashSize=16M,PSRAM=opi,PartitionScheme=custom,CDCOnBoot=cdc,LoopCore=0,EventsCore=0"
$out = Join-Path $PSScriptRoot "..\build"
arduino-cli compile -b $fqbn --warnings default --build-property upload.maximum_size=4194304 --build-property compiler.optimization_flags=-O2 --output-dir $out $PSScriptRoot
if ($LASTEXITCODE) { exit 1 }
if ($Port) { arduino-cli upload -b $fqbn -p $Port --input-dir $out $PSScriptRoot }
