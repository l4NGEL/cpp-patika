# C++ Patikası kurulumu (Windows)
#   .\kurulum.ps1              -> araçları kontrol eder, OpenCV'yi indirir, Ödev 01'i derleyip dener
#   .\kurulum.ps1 -OpenCVYok   -> OpenCV'yi indirmez (yalnız Ödev 26-28 onu kullanır, sonra da kurabilirsin)
param([switch]$OpenCVYok)

$ErrorActionPreference = 'Stop'
[Console]::OutputEncoding = [System.Text.Encoding]::UTF8
$kok = $PSScriptRoot

function Tamam($m) { Write-Host "  [OK] $m" -ForegroundColor Green }
function Eksik($m) { Write-Host "  [!]  $m" -ForegroundColor Yellow }

Write-Host "`n== 1/4 Visual Studio C++ derleyicisi ==" -ForegroundColor Cyan
$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
$vs = $null
if (Test-Path $vswhere) {
    $vs = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
}
if (-not $vs) {
    Eksik "Visual Studio 2022 bulunamadı. Community sürümünü kur: https://visualstudio.microsoft.com/tr/vs/community/"
    Eksik "Kurulumda 'C++ ile masaüstü geliştirme' iş yükünü seç. Sonra bu betiği yeniden çalıştır."
    exit 1
}
Tamam "Visual Studio: $vs"

Write-Host "`n== 2/4 CMake ==" -ForegroundColor Cyan
$cmake = (Get-Command cmake -ErrorAction SilentlyContinue).Source
if (-not $cmake) {
    $aday = Join-Path $vs 'Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe'
    if (Test-Path $aday) { $cmake = $aday }
}
if (-not $cmake) {
    Eksik "CMake yok. Visual Studio Installer > Değiştir > 'C++ CMake tools for Windows' bileşenini ekle."
    exit 1
}
Tamam "CMake: $cmake"

Write-Host "`n== 3/4 Kütüphaneler ==" -ForegroundColor Cyan
if (Test-Path (Join-Path $kok 'ucuncu\eigen\Eigen\Dense')) { Tamam 'Eigen 3.4.0 (repoda hazır)' }
else { Eksik 'ucuncu\eigen eksik: repoyu yeniden klonla.' }

$ocv = Join-Path $kok 'ucuncu\opencv\build\OpenCVConfig.cmake'
if (Test-Path $ocv) {
    Tamam 'OpenCV 4.14.0 zaten kurulu'
} elseif ($OpenCVYok) {
    Eksik 'OpenCV atlandı (Ödev 26-28 için sonra: .\kurulum.ps1)'
} else {
    $url = 'https://github.com/opencv/opencv/releases/download/4.14.0/opencv-4.14.0-windows.exe'
    $gecici = Join-Path $env:TEMP 'opencv-4.14.0-windows.exe'
    Write-Host "  OpenCV 4.14.0 indiriliyor (~200 MB, resmi GitHub sürümü)..."
    $ProgressPreference = 'SilentlyContinue'
    Invoke-WebRequest -Uri $url -OutFile $gecici
    Write-Host '  Açılıyor...'
    $hedef = Join-Path $kok 'ucuncu'
    Start-Process -FilePath $gecici -ArgumentList "-o`"$hedef`"", '-y' -Wait
    Remove-Item $gecici -ErrorAction SilentlyContinue
    if (Test-Path $ocv) { Tamam 'OpenCV 4.14.0 kuruldu: ucuncu\opencv' }
    else { Eksik 'OpenCV açılamadı. README''deki elle kurulum adımına bak.' }
}

Write-Host "`n== 4/4 Deneme: Ödev 01 derleniyor ==" -ForegroundColor Cyan
$build = Join-Path $kok 'build'
& $cmake -S $kok -B $build -G 'Visual Studio 17 2022' -A x64 | Out-Null
if ($LASTEXITCODE -ne 0) { Eksik 'CMake yapılandırması başarısız.'; exit 1 }
& $cmake --build $build --config Debug --target odev01 -- /nologo /verbosity:quiet | Out-Null
if ($LASTEXITCODE -ne 0) { Eksik 'Ödev 01 derlenemedi.'; exit 1 }
Tamam 'Derleme çalışıyor. Testler şimdilik kırmızı: bu normal, kodu sen yazacaksın.'

Write-Host "`nHazırsın. Başlamak için:" -ForegroundColor Cyan
Write-Host '  patika.cmd            (tarayıcı arayüzü, Python 3 gerekir)'
Write-Host '  .\kontrol.ps1 01      (komut satırından test)'
