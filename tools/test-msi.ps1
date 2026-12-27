# Installs the game, plays it, takes a screenshot and removes the game.
# It changes the system, so run it as an administrator on a machine that nobody needs.
#
# tools/test-msi.ps1 <msi file> <screenshot to make>
param(
    [Parameter(Mandatory)] [string] $Package,
    [Parameter(Mandatory)] [string] $Screenshot
)
$ErrorActionPreference = 'Stop'
$Package = (Resolve-Path $Package).Path
$version = (Split-Path $Package -Leaf).Split('-')[1]
$folder = "$env:ProgramFiles\Snake"
$shortcut = "$env:ProgramData\Microsoft\Windows\Start Menu\Programs\Snake.lnk"

function Invoke-Installer([string] $Action) {
    $log = New-TemporaryFile
    $installer = Start-Process msiexec -Wait -PassThru -ArgumentList $Action, "`"$Package`"", '/qn', '/norestart', '/l*v', "`"$log`""
    if ($installer.ExitCode -ne 0) {
        Get-Content $log | Select-Object -Last 100 | Write-Output
        throw "msiexec $Action failed with code $($installer.ExitCode)"
    }
}

# What "Installed apps" in the settings shows.
function Get-InstalledGame {
    Get-ItemProperty 'HKLM:\Software\Microsoft\Windows\CurrentVersion\Uninstall\*' |
        Where-Object { $_.PSObject.Properties['DisplayName'] -and $_.DisplayName -eq 'Snake' }
}

if ((Test-Path $folder) -or (Get-InstalledGame)) {
    throw 'The game is already here'
}
Invoke-Installer '/i'
$installed = @(Get-InstalledGame)
if ($installed.Count -ne 1 -or $installed[0].DisplayVersion -ne $version) {
    throw "Wrong game in the list of the installed apps: $($installed | Out-String)"
}
if ((Get-Item "$folder\Snake.exe").VersionInfo.ProductVersion -ne $version) {
    throw 'Wrong version in the properties of the program'
}

# Only what every Windows has, so that the game cannot use libraries of this machine.
$env:PATH = "$env:SystemRoot\System32;$env:SystemRoot"
Start-Process $shortcut
$game = $null
for ($i = 0; $i -lt 60; ++$i) {
    Start-Sleep -Milliseconds 500
    $game = Get-Process Snake -ErrorAction SilentlyContinue
    if ($game -and $game.MainWindowTitle -eq 'Snake') {
        break
    }
}
if (-not $game -or $game.MainWindowTitle -ne 'Snake') {
    throw 'The window of the game did not open'
}
if ($game.Path -ne "$folder\Snake.exe") {
    throw "The shortcut starts $($game.Path)"
}
Start-Sleep 2

Add-Type -AssemblyName System.Drawing, System.Windows.Forms
Add-Type -Namespace Native -Name Window -MemberDefinition @'
[DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr window);
'@

function Get-Screen {
    $size = [Windows.Forms.Screen]::PrimaryScreen.Bounds.Size
    $picture = [Drawing.Bitmap]::new($size.Width, $size.Height)
    $graphics = [Drawing.Graphics]::FromImage($picture)
    $graphics.CopyFromScreen([Drawing.Point]::Empty, [Drawing.Point]::Empty, $size)
    $graphics.Dispose()
    $picture
}

# Every fourth pixel in every fourth line is enough: a segment of the snake is 20 pixels wide.
function Measure-Snake([Drawing.Bitmap] $Picture) {
    $count = 0
    for ($y = 0; $y -lt $Picture.Height; $y += 4) {
        for ($x = 0; $x -lt $Picture.Width; $x += 4) {
            $color = $Picture.GetPixel($x, $y)
            if ($color.G -eq 255 -and $color.R -ge 64 -and $color.R -lt 112 -and $color.B -ge 64 -and $color.B -lt 112) {
                ++$count
            }
        }
    }
    $count
}

$before = Measure-Snake (Get-Screen)
[void] [Native.Window]::SetForegroundWindow($game.MainWindowHandle)
[Windows.Forms.SendKeys]::SendWait('{ENTER}')
Start-Sleep 1
$picture = Get-Screen
$picture.Save($Screenshot)
$after = Measure-Snake $picture
Write-Output "Points of the snake: $before before Enter, $after after it"
if ($before -ne 0 -or $after -lt 20) {
    throw 'The game did not start'
}
if (-not $game.CloseMainWindow() -or -not $game.WaitForExit(10000)) {
    throw 'The game does not close'
}

Invoke-Installer '/x'
if ((Test-Path $folder) -or (Test-Path $shortcut) -or (Get-InstalledGame)) {
    throw 'Something is left after the game was removed'
}
Write-Output 'The installer works'
