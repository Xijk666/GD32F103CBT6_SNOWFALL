$ErrorActionPreference = "Stop"

$Root = Split-Path -Parent $MyInvocation.MyCommand.Path
$BuildDir = Join-Path $Root "build"
$ObjDir = Join-Path $BuildDir "obj"

$toolCandidates = @(
    (Get-Command "arm-none-eabi-gcc.exe" -ErrorAction SilentlyContinue).Source,
    "C:\SysGCC\arm-eabi\bin\arm-none-eabi-gcc.exe",
    "C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\14.3 rel1\bin\arm-none-eabi-gcc.exe"
) | Where-Object { $_ -and (Test-Path $_) }

if (-not $toolCandidates) {
    throw "arm-none-eabi-gcc.exe not found. Install Arm GNU Toolchain or add it to PATH."
}

$Gcc = $toolCandidates[0]
$BinDir = Split-Path -Parent $Gcc
$Objcopy = Join-Path $BinDir "arm-none-eabi-objcopy.exe"
$Size = Join-Path $BinDir "arm-none-eabi-size.exe"

New-Item -ItemType Directory -Force -Path $BuildDir, $ObjDir | Out-Null

$includes = @(
    "Core\Inc",
    "Drivers\CMSIS\Include",
    "Drivers\CMSIS\Device\GD\GD32F10x\Include",
    "Drivers\GD32F10x_standard_peripheral\Include"
) | ForEach-Object { "-I$(Join-Path $Root $_)" }

$cflags = @(
    "-mcpu=cortex-m3",
    "-mthumb",
    "-std=c11",
    "-Os",
    "-ffunction-sections",
    "-fdata-sections",
    "-Wall",
    "-Wextra",
    "-Wno-unused-parameter",
    "-DGD32F10X_MD",
    "-DUSE_STDPERIPH_DRIVER"
) + $includes

$sources = @(
    "Core\Startup\startup_gd32f103cbt6.c",
    "Core\Src\board.c",
    "Core\Src\main.c",
    "Core\Src\ssd1306.c",
    "Core\Src\ssd1306_fonts.c",
    "Drivers\CMSIS\Device\GD\GD32F10x\Source\system_gd32f10x.c",
    "Drivers\GD32F10x_standard_peripheral\Source\gd32f10x_gpio.c",
    "Drivers\GD32F10x_standard_peripheral\Source\gd32f10x_i2c.c",
    "Drivers\GD32F10x_standard_peripheral\Source\gd32f10x_misc.c",
    "Drivers\GD32F10x_standard_peripheral\Source\gd32f10x_rcu.c",
    "Drivers\GD32F10x_standard_peripheral\Source\gd32f10x_timer.c"
)

$objects = @()
foreach ($src in $sources) {
    $srcPath = Join-Path $Root $src
    $objName = ($src -replace '[\\/:]', '_') -replace '\.c$', '.o'
    $objPath = Join-Path $ObjDir $objName
    & $Gcc @cflags -c $srcPath -o $objPath
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    $objects += $objPath
}

$elf = Join-Path $BuildDir "GD32F103CBT6_SNOWFALL.elf"
$hex = Join-Path $BuildDir "GD32F103CBT6_SNOWFALL.hex"
$bin = Join-Path $BuildDir "GD32F103CBT6_SNOWFALL.bin"
$map = Join-Path $BuildDir "GD32F103CBT6_SNOWFALL.map"
$ld = Join-Path $Root "GD32F103CBT6_FLASH.ld"

$ldflags = @(
    "-mcpu=cortex-m3",
    "-mthumb",
    "-T$ld",
    "-Wl,-Map=$map",
    "-Wl,--gc-sections",
    "-specs=nano.specs",
    "-specs=nosys.specs"
)

& $Gcc @ldflags @objects -lm -lc -lnosys -o $elf
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

& $Objcopy -O ihex $elf $hex
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

& $Objcopy -O binary $elf $bin
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

& $Size $elf
Write-Host "Built:"
Write-Host "  $elf"
Write-Host "  $hex"
Write-Host "  $bin"
