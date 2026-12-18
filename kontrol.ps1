# Kullanım:  .\kontrol.ps1 01        (odev01'i derler ve testini koşar)
#            .\kontrol.ps1 01 02     (günün iki ödevi birden)
param([Parameter(Mandatory = $true, ValueFromRemainingArguments = $true)][string[]]$Odev)

$ErrorActionPreference = 'Stop'
$kok = $PSScriptRoot

# CMake: PATH'te yoksa Visual Studio'nun kendi CMake'ini kullan
$cmake = (Get-Command cmake -ErrorAction SilentlyContinue).Source
if (-not $cmake) {
    $vsCmake = Get-ChildItem 'C:\Program Files\Microsoft Visual Studio\*\*\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe' -ErrorAction SilentlyContinue | Select-Object -First 1
    if ($vsCmake) { $cmake = $vsCmake.FullName }
}
if (-not $cmake) {
    Write-Host "CMake bulunamadı. Visual Studio Installer'dan 'C++ CMake tools for Windows' bileşenini kur." -ForegroundColor Red
    exit 1
}

$build = Join-Path $kok 'build'
# Yeni ödev klasörü eklenince CMake'in görmesi için her seferinde yapılandır (hızlıdır)
& $cmake -S $kok -B $build -G 'Visual Studio 17 2022' -A x64 | Out-Null
if ($LASTEXITCODE -ne 0) { Write-Host 'Yapılandırma başarısız.' -ForegroundColor Red; exit 1 }

[Console]::OutputEncoding = [System.Text.Encoding]::UTF8
$kirmizi = 0
foreach ($o in $Odev) {
    $hedef = 'odev' + $o.PadLeft(2, '0')
    if (-not (Test-Path (Join-Path $kok "odevler\$hedef"))) {
        Write-Host "odevler\$hedef bulunamadı." -ForegroundColor Red
        $kirmizi++; continue
    }
    Write-Host "== $hedef derleniyor ==" -ForegroundColor Cyan
    & $cmake --build $build --config Debug --target $hedef -- /nologo /verbosity:minimal
    if ($LASTEXITCODE -ne 0) {
        Write-Host 'Derleme hatası: yukarıdaki ilk "error" satırını oku, dosya ve satır numarası orada.' -ForegroundColor Red
        $kirmizi++; continue
    }
    Write-Host "== $hedef testleri ==" -ForegroundColor Cyan
    & (Join-Path $build "Debug\$hedef.exe")
    if ($LASTEXITCODE -ne 0) { $kirmizi++ }
    Write-Host ''
}
exit $kirmizi
