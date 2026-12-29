# Mesure les deux configurations de VR-18 : taille du dossier livré (en Ko)
# et temps de démarrage (en ms, jusqu'à l'apparition de la fenêtre).
# À lancer dans le terminal de NKCode (là où jenga 2.12 répond), depuis n'importe où.
param(
    [string]$Src = "C:\Users\HP\Documents\GitHub\vr18-panneau-outils\src",
    [int]$Essais = 5
)

Set-Location $Src
if (-not (Test-Path "Kits\R3D\R3D.jenga")) {
    Write-Host "Introuvable : $Src\Kits\R3D\R3D.jenga" -ForegroundColor Red
    exit 1
}

function Mesurer([string]$Config) {
    Write-Host "== $Config : construction ==" -ForegroundColor Cyan
    jenga build --config $Config | Out-Host
    if ($LASTEXITCODE -ne 0) {
        Write-Host "La construction $Config a échoué." -ForegroundColor Red
        exit 1
    }

    $exe = Get-ChildItem -Path "Build" -Recurse -Filter "PanneauOutils.exe" |
        Where-Object { $_.FullName -match $Config } |
        Sort-Object LastWriteTime -Descending | Select-Object -First 1
    if (-not $exe) {
        Write-Host "PanneauOutils.exe introuvable pour $Config sous src\Build." -ForegroundColor Red
        exit 1
    }

    # Taille : tout le dossier de l'exécutable, c'est ce qu'on livrerait.
    $octets = (Get-ChildItem -Path $exe.DirectoryName -Recurse -File | Measure-Object -Property Length -Sum).Sum
    $ko = [math]::Round($octets / 1024)

    # Démarrage : du lancement à l'apparition de la fenêtre, plusieurs fois.
    $temps = @()
    for ($i = 1; $i -le $Essais; $i++) {
        $chrono = [System.Diagnostics.Stopwatch]::StartNew()
        $p = Start-Process -FilePath $exe.FullName -WorkingDirectory $exe.DirectoryName -PassThru
        while ($p.MainWindowHandle -eq 0 -and -not $p.HasExited -and $chrono.ElapsedMilliseconds -lt 30000) {
            Start-Sleep -Milliseconds 5
            $p.Refresh()
        }
        $chrono.Stop()
        $ms = $chrono.ElapsedMilliseconds
        Write-Host ("  essai {0} : {1} ms" -f $i, $ms)
        $temps += $ms
        if (-not $p.HasExited) { Stop-Process -Id $p.Id -Force }
        Start-Sleep -Seconds 1
    }
    $tri = $temps | Sort-Object
    $mediane = $tri[[int][math]::Floor($tri.Count / 2)]
    Write-Host ("{0} : {1} Ko, démarrage médian {2} ms (premier essai {3} ms)" -f $Config, $ko, $mediane, $temps[0]) -ForegroundColor Green
    return @($ko, $mediane)
}

$debug = Mesurer "Debug"
$release = Mesurer "Release"
Write-Host ""
Write-Host "Ligne pour configurations.cpp :"
Write-Host ("{0} {1}" -f $debug[0], $release[0])
Write-Host ("{0} {1}" -f $debug[1], $release[1])
