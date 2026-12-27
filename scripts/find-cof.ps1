# coop-fixes-008: locate ...\steamapps\common\Cry of Fear\cryoffear on any PC
# from Steam's own registry entry and library list. Dot-sourced; read only.
# Launcher (Katz, 2026-10-30): the .exe runs these scripts without a console
# window and sets COF_LAUNCHER=1; a step line then moves its progress bar.
# Written straight to stdout so no function result changes; a console
# never show it.
function Write-CofStep([int]$Percent,[string]$Text) {
    if ($env:COF_LAUNCHER -eq '1') { [Console]::Out.WriteLine('##cof-progress '+$Percent+' '+$Text); [Console]::Out.Flush() }
}
# v0.10.6 (tester's launcher.log 2026-11-10): Windows Defender (or another antivirus) refused to let a co-op
# file be read: ERROR_VIRUS_INFECTED 0x800700E1 or ERROR_VIRUS_DELETED 0x800700E2 in the exception chain.
function Test-CofBlocked($Exception) {
    for ($e=$Exception; $null -ne $e; $e=$e.InnerException) { if ($e.HResult -eq -2147024671 -or $e.HResult -eq -2147024670) { return $true } }
    return $false
}
# The steps, in plain ASCII. launcher.log keeps every line; the launcher shows the HELP: lines.
function Write-CofBlocked([string]$Path) {
    Write-Output ('Windows Defender (or another antivirus) blocked this file: '+$Path)
    Write-Output 'This is a known false alarm: the co-op files are new and not signed. To install:'
    Write-Output '  1. Open Windows Security > Virus & threat protection > Protection history.'
    Write-Output '     Open the entry for this file and choose Actions > Allow on device (or Restore).'
    Write-Output '  2. Virus & threat protection settings > Manage settings > Exclusions > Add an exclusion >'
    Write-Output '     Folder, twice: the extracted "Cry of Fear Co-op" folder, and the game''s cryoffear\cl_dlls'
    Write-Output '     folder (Install puts the co-op adapter storycoop_rc4.dll there).'
    Write-Output '  3. Extract the ZIP again over the same folder (the antivirus may have removed the file).'
    Write-Output '  4. Click Install again.'
    Write-Output ('HELP: Windows Defender blocked '+[IO.Path]::GetFileName($Path)+' (a false alarm).')
    Write-Output 'HELP: Allow it in Windows Security > Protection history, exclude the co-op folder and cl_dlls,'
    Write-Output 'HELP: extract the ZIP again and click Install. All steps: READ ME.txt.'
}
# v0.10.7 (code review F2): Get-FileHash in Windows PowerShell 5.1 catches the read error and writes a new
# one without it, so the antivirus code is lost; this hash keeps it. A blocked read prints the steps.
function Get-CofSha([string]$Path) {
    try { $stream=[IO.File]::OpenRead($Path) }
    catch { if (Test-CofBlocked $_.Exception) { Write-CofBlocked $Path; throw ('Windows Defender blocked '+[IO.Path]::GetFileName($Path)+' (a false alarm). See the steps above.') }; throw }
    $digest=[Security.Cryptography.SHA256]::Create()
    try { return ([BitConverter]::ToString($digest.ComputeHash($stream))).Replace('-','').ToLowerInvariant() } finally { $digest.Dispose(); $stream.Dispose() }
}
# v0.10.7 (code review F2; tester's launcher.log 2026-11-10: "Already current: 236 file(s)" but no adapter in
# cl_dlls): an antivirus can take the installed adapter away after Install. The co-op maps are there and
# storycoop_rc4.dll is not: the same steps as a blocked file.
function Test-CofAdapterGone([string]$GameDirectory) {
    return [IO.File]::Exists((Join-Path $GameDirectory 'maps\cof_campaign_story4.bsp')) -and -not [IO.File]::Exists((Join-Path $GameDirectory 'cl_dlls\storycoop_rc4.dll'))
}
function Assert-CofAdapter([string]$GameDirectory) {
    if (-not (Test-CofAdapterGone $GameDirectory)) { return }
    Write-CofBlocked (Join-Path $GameDirectory 'cl_dlls\storycoop_rc4.dll')
    throw 'storycoop_rc4.dll is missing from cryoffear\cl_dlls although the co-op maps are installed: Windows Defender (or another antivirus) most likely removed it (a false alarm). See the steps above.'
}
function Find-CofGameDirectory {
    $roots=New-Object System.Collections.Generic.List[string]
    foreach ($key in @(@('HKCU:\Software\Valve\Steam','SteamPath'),@('HKLM:\SOFTWARE\WOW6432Node\Valve\Steam','InstallPath'),@('HKLM:\SOFTWARE\Valve\Steam','InstallPath'))) {
        try { $value=(Get-ItemProperty -LiteralPath $key[0] -Name $key[1] -ErrorAction Stop).($key[1]); if ($value) { $roots.Add(([string]$value).Replace('/','\')) } } catch {}
    }
    $libraries=New-Object System.Collections.Generic.List[string]
    foreach ($root in $roots) {
        $libraries.Add($root)
        $vdf=Join-Path $root 'steamapps\libraryfolders.vdf'
        if ([IO.File]::Exists($vdf)) { foreach ($m in [regex]::Matches([IO.File]::ReadAllText($vdf),'"path"\s+"([^"]+)"')) { $libraries.Add($m.Groups[1].Value.Replace('\\','\')) } }
    }
    $libraries.Add('D:\SteamLibrary')
    # v0.5 ("not installed" reports): a library can hold an old copy of the game
    # Steam no longer uses. The library with Steam's own install record for Cry
    # of Fear (steamapps\appmanifest_223710.acf) wins; otherwise the first copy.
    $first=$null
    foreach ($library in $libraries) {
        $candidate=Join-Path $library 'steamapps\common\Cry of Fear\cryoffear'
        if (-not [IO.File]::Exists((Join-Path $candidate 'cl_dlls\hl.dll'))) { continue }
        if ([IO.File]::Exists((Join-Path $library 'steamapps\appmanifest_223710.acf'))) { return [IO.Path]::GetFullPath($candidate) }
        if (-not $first) { $first=[IO.Path]::GetFullPath($candidate) }
    }
    return $first
}
# coop-fixes-013 (user: names showed as "Unknown"): Cry of Fear keeps the
# player name from its own config.cfg (name "Unknown"). The launchers pass the
# Steam display name of the account that signed in last (Steam's own
# config\loginusers.vdf, MostRecent 1) as +name; the game then saves it in
# config.cfg itself. Only the display name is read; nothing is written.
function Get-SteamPersonaName {
    try {
        $root=[string](Get-ItemProperty -LiteralPath 'HKCU:\Software\Valve\Steam' -Name SteamPath -ErrorAction Stop).SteamPath
        $vdf=Join-Path $root.Replace('/','\') 'config\loginusers.vdf'
        if (-not [IO.File]::Exists($vdf)) { return $null }
        $text=[IO.File]::ReadAllText($vdf,[Text.Encoding]::UTF8)
        $chosen=$null
        foreach ($block in [regex]::Matches($text,'"\d{17}"\s*\{([^{}]*)\}')) {
            $body=$block.Groups[1].Value
            $persona=[regex]::Match($body,'"PersonaName"\s+"([^"]*)"')
            if (-not $persona.Success) { continue }
            if ([regex]::IsMatch($body,'"MostRecent"\s+"1"') -or -not $chosen) { $chosen=$persona.Groups[1].Value }
        }
        if (-not $chosen) { return $null }
        # Letters, digits, spaces and common punctuation only; never quotes,
        # semicolons or backslashes (they would end the console command).
        $clean=(-join ($chosen.ToCharArray() | Where-Object { [int]$_ -ge 32 -and [int]$_ -lt 0x2000 -and '";\%'.IndexOf($_) -lt 0 })).Trim()
        if ($clean.Length -gt 31) { $clean=$clean.Substring(0,31).Trim() }
        if ($clean) { return $clean } else { return $null }
    } catch { return $null }
}
function Find-SteamExe {
    try { $path=Join-Path ([string](Get-ItemProperty -LiteralPath 'HKCU:\Software\Valve\Steam' -Name SteamPath -ErrorAction Stop).SteamPath) 'steam.exe'; if ([IO.File]::Exists($path)) { return $path } } catch {}
    foreach ($key in 'HKLM:\SOFTWARE\WOW6432Node\Valve\Steam','HKLM:\SOFTWARE\Valve\Steam') { try { $path=Join-Path ([string](Get-ItemProperty -LiteralPath $key -Name InstallPath -ErrorAction Stop).InstallPath) 'steam.exe'; if ([IO.File]::Exists($path)) { return $path } } catch {} }
    return $null
}
# v0.3 (tester: the commands only worked "as administrator"). Two Windows
# causes: a game folder Windows protects (for example under Program Files)
# cannot be written by a normal user, and a Steam that runs as administrator
# ignores -applaunch requests from a normal window. The commands check both
# and, when needed, run themselves again as administrator (one Windows
# prompt) instead of failing half way.
function Test-CofAdmin {
    return ([Security.Principal.WindowsPrincipal][Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)
}
function Test-CofWritable([string]$Directory) {
    try { $probe=Join-Path $Directory ('.coop-write-test-'+[guid]::NewGuid().ToString('N')); [IO.File]::WriteAllText($probe,'x'); [IO.File]::Delete($probe); return $true } catch { return $false }
}
function Test-SteamElevated {
    foreach ($s in @(Get-Process -Name 'steam' -ErrorAction SilentlyContinue)) { try { [void]$s.MainModule } catch { return $true } }
    return $false
}
function Invoke-CofElevated([string]$Script,[string[]]$Arguments,[string]$Why) {
    Write-Output $Why
    Write-Output 'Windows will now ask once for administrator permission; this command continues in a new window.'
    $command="& '"+$Script.Replace("'","''")+"' "+($Arguments -join ' ')+"; Write-Host ''; Read-Host 'Press Enter to close this window'"
    try { $child=Start-Process -FilePath 'powershell.exe' -ArgumentList @('-NoProfile','-ExecutionPolicy','Bypass','-Command',$command) -Verb RunAs -Wait -PassThru }
    catch { throw 'Administrator permission was refused. Run this command again and choose Yes, or right-click it and pick "Run as administrator".' }
    exit $child.ExitCode
}

# v0.4 (Katz 2026-10-18: the launcher must open the co-op game at once).
# Steam -applaunch 223710 starts the game's own CoFLaunchApp.exe, which waits
# for its LAUNCH button (seen on this PC with the v0.4 launcher). That window
# writes steam_appid.txt (223710) in the game root and starts
# "cof.exe -game cryoffear <arguments>" there. With Steam running, do exactly
# that; otherwise (or without cof.exe) fall back to Steam -applaunch.
# 2026-12-27 (AMD player: "COM_LoadFile: not enough space for models/weapons/mobile/v_mobile.mdl"): cof.exe is a
# 32-bit program that may use 2 GB of addresses, and the game, the graphics driver and the maps fill them. One bit in
# the file's header (large address aware, 0x20 at 0x106) gives it 4 GB on 64-bit Windows. Install makes cof_coop.exe
# beside cof.exe from the player's own file, only from the version named here, and the co-op launcher starts that one.
# cof.exe itself is never changed, and playing without the launcher uses it as before. When the copy cannot be used,
# cof.exe starts as always. STORYCOOP_4GB tells the adapter which it was; it writes that to the log.
$CofCopyName='cof_coop.exe'
$CofExeSha='d8d5006ecc06f2b4523512f324aa662dc078cb2765f492a8823563ac84282aea'
$CofCopySha='dd2109408f1d2809d8acc6ba2a5bfde82dfa3ae5815c6a50724e35fb07b5f128'
# The names a running game can have (setup, host, join; launcher\CoopLauncher.cs IsGameRunning has the same list).
$CofProcessNames=@('cof','cof_coop','cryoffear','hl')
# A cof.exe that already has the bit (the developers' own crash patch replaces cof.exe) needs no copy.
function Test-CofLargeAddress([byte[]]$Bytes) {
    if ($Bytes.Length -lt 0x40) { return $false }
    $pe=[BitConverter]::ToInt32($Bytes,0x3c); if ($pe -lt 0 -or $pe+24 -gt $Bytes.Length -or [BitConverter]::ToUInt32($Bytes,$pe) -ne 0x4550) { return $false }
    return ([BitConverter]::ToUInt16($Bytes,$pe+22) -band 0x20) -ne 0
}
# Which file to start: {exe; on; why}. Reads only, never throws.
function Get-CofExe([string]$GameDirectory) {
    $root=Split-Path ([IO.Path]::GetFullPath($GameDirectory)) -Parent
    $own=Join-Path $root 'cof.exe'; $copy=Join-Path $root $CofCopyName
    try {
        if (-not [IO.File]::Exists($own)) { return @{exe=$own;on=$false;why='cof.exe is missing'} }
        if (Test-CofLargeAddress ([IO.File]::ReadAllBytes($own))) { return @{exe=$own;on=$true;why='cof.exe has it already'} }
        if (-not [IO.File]::Exists($copy)) { return @{exe=$own;on=$false;why='cof_coop.exe is missing (not installed, or removed by an antivirus)'} }
        if ((Get-CofSha $own) -cne $CofExeSha) { return @{exe=$own;on=$false;why='this cof.exe is another version'} }
        if ((Get-CofSha $copy) -cne $CofCopySha) { return @{exe=$own;on=$false;why='cof_coop.exe is damaged or not ours'} }
        return @{exe=$copy;on=$true;why='cof_coop.exe'}
    } catch { return @{exe=$own;on=$false;why='cof_coop.exe or cof.exe could not be read (blocked by an antivirus?)'} }
}
# Install: makes the copy when it can and says so. The mod works without it, so nothing here stops the installation.
function Install-CofCopy([string]$GameDirectory) {
    $root=Split-Path ([IO.Path]::GetFullPath($GameDirectory)) -Parent
    $own=Join-Path $root 'cof.exe'; $copy=Join-Path $root $CofCopyName
    try {
        if (-not [IO.File]::Exists($own)) { return '4 GB mode: not available (cof.exe is missing).' }
        $bytes=[IO.File]::ReadAllBytes($own)
        if (Test-CofLargeAddress $bytes) { return '4 GB mode: your cof.exe has it already.' }
        if ((Get-CofSha $own) -cne $CofExeSha) { return '4 GB mode: not available (this cof.exe is another version). The co-op game starts as before.' }
        if ([IO.File]::Exists($copy)) {
            if ((Get-CofSha $copy) -ceq $CofCopySha) { return '4 GB mode: ready (cof_coop.exe).' }
            return '4 GB mode: not available (a different cof_coop.exe is in the game folder; it was left alone).'
        }
        $pe=[BitConverter]::ToInt32($bytes,0x3c); $bytes[$pe+22]=$bytes[$pe+22] -bor 0x20
        [IO.File]::WriteAllBytes($copy,$bytes)
        if ((Get-CofSha $copy) -cne $CofCopySha) { [IO.File]::Delete($copy); return '4 GB mode: not available (the copy did not come out right). The co-op game starts as before.' }
        return '4 GB mode: ready (cof_coop.exe, made from your own cof.exe; cof.exe is not changed).'
    } catch { return ('4 GB mode: not available ('+$_.Exception.Message+'). The co-op game starts as before.') }
}
# Uninstall: only a file that is exactly our copy goes.
function Remove-CofCopy([string]$GameDirectory) {
    $copy=Join-Path (Split-Path ([IO.Path]::GetFullPath($GameDirectory)) -Parent) $CofCopyName
    try {
        if (-not [IO.File]::Exists($copy)) { return $null }
        if ((Get-CofSha $copy) -cne $CofCopySha) { return 'Left in place (not from this project, or changed since): cof_coop.exe' }
        [IO.File]::Delete($copy); return 'Removed cof_coop.exe (the co-op copy of cof.exe; cof.exe itself was never changed).'
    } catch { return ('cof_coop.exe could not be removed: '+$_.Exception.Message) }
}
function Start-CofGame([string]$GameDirectory,[string[]]$Arguments) {
    $root=Split-Path ([IO.Path]::GetFullPath($GameDirectory)) -Parent
    $exe=Join-Path $root 'cof.exe'
    if ([IO.File]::Exists($exe) -and (Get-Process -Name 'steam' -ErrorAction SilentlyContinue)) {
        $appId=Join-Path $root 'steam_appid.txt'
        if (-not [IO.File]::Exists($appId)) { [IO.File]::WriteAllText($appId,'223710') }
        $start=Get-CofExe $GameDirectory; $env:STORYCOOP_4GB=$(if ($start.on) { 'on: ' } else { 'off: ' })+$start.why
        try { Start-Process -FilePath $start.exe -WorkingDirectory $root -ArgumentList (@('-game','cryoffear')+$Arguments) -ErrorAction Stop }
        catch {
            # An antivirus or a Windows policy refused the copy: the game's own file, as before.
            if ($start.exe -eq $exe) { throw }
            $env:STORYCOOP_4GB='off: Windows or an antivirus did not start cof_coop.exe'
            Start-Process -FilePath $exe -WorkingDirectory $root -ArgumentList (@('-game','cryoffear')+$Arguments)
        }
        return 'direct'
    }
    $steam=Find-SteamExe; if (-not $steam) { throw 'Steam was not found.' }
    Start-Process -FilePath $steam -ArgumentList (@('-applaunch','223710')+$Arguments) -WindowStyle Hidden
    return 'steam'
}
# v0.5 (playtest crash dumps): both testers ran the third-party add-on
# "RebuiltSimon" (cryoffear\addons\RebuiltSimonCoFManager.dll, fastrun.dll).
# Every co-op CRASH line in their logs was inside RebuiltSimonCoFManager.dll, and
# it changes movement speed. It is not part of Cry of Fear or of this mod; the
# setup and the launchers name it and tell the player to move it out for co-op.
# Nothing is moved or deleted here.
# v0.10.2 (Katz: "fix compatibility issues with the RebuiltSimon mod"): the joining
# player's crash in RebuiltSimonCoFManager.dll came from its stamina write through
# the engine's sv_player, which points at freed memory on a game that runs no
# server; the adapter now keeps it on a blank player (qol2-runtime.hpp, item 6).
# Katz 2026-11-07: that fix is not tested, so RebuiltSimon stays a known limit and
# is named with that note; any other add-on still gets the advice to move it out.
function Get-CofAddons([string]$GameDirectory) {
    $dir=Join-Path $GameDirectory 'addons'
    if (-not [IO.Directory]::Exists($dir)) { return @() }
    return @(Get-ChildItem -LiteralPath $dir -Filter '*.dll' -File -ErrorAction SilentlyContinue | ForEach-Object { $_.Name })
}
function Write-CofAddonWarning([string]$GameDirectory) {
    $addons=@(Get-CofAddons $GameDirectory)
    if (-not $addons.Count) { return }
    $known=@($addons | Where-Object { $_ -match '^(RebuiltSimonCoFManager|fastrun)\.dll$' })
    $other=@($addons | Where-Object { $_ -notmatch '^(RebuiltSimonCoFManager|fastrun)\.dll$' })
    if ($known.Count) { Write-Host 'RebuiltSimon found in the addons folder. It crashed joining players in our tests; this version has an untested fix. If the game crashes, move the "addons" folder out while playing co-op.' }
    if (-not $other.Count) { return }
    Write-Warning ('Cry of Fear add-ons found in '+(Join-Path $GameDirectory 'addons')+': '+($other -join ', ')+'.')
    Write-Warning 'For co-op, close the game and move these add-ons out of the "addons" folder (for example to your Desktop). Put them back afterwards for single player.'
}