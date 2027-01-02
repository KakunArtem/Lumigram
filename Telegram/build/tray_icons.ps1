# Writes the monochrome tray icons in Resources\icons: the app icon in
# miniature, a squircle outline with the cat R inside. Run it again
# whenever the tray glyph changes:
#
#   powershell -ExecutionPolicy Bypass -File Telegram\build\tray_icons.ps1
#
# The glyph is drawn on the 16 px grid (64 units = 1 px at 16 px). It's
# saved as a filled outline, not a stroke, because Linux recolors symbolic
# icons by their fill.

$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName PresentationCore, WindowsBase

$icons = (Resolve-Path (Join-Path $PSScriptRoot '..\Resources\icons')).Path
$culture = [Globalization.CultureInfo]::InvariantCulture
$absolute = [Windows.Media.ToleranceType]::Absolute
$tolerance = 0.25

# The tile: a squircle (superellipse, exponent 3) with a 1.5 px outline,
# 6.95 px from the centre to the middle of the line.
$squircle = for ($i = 0; $i -lt 360; $i++) {
    $t = $i * [Math]::PI / 180
    $c = [Math]::Cos($t); $s = [Math]::Sin($t)
    New-Object Windows.Point `
        (512 + 444.8 * [Math]::Sign($c) * [Math]::Pow([Math]::Abs($c), 2 / 3)), `
        (512 + 444.8 * [Math]::Sign($s) * [Math]::Pow([Math]::Abs($s), 2 / 3))
}
$strokeWidth = 96

# The unread dot, top right. It matches the one tray_win.cpp draws: cx 12.1,
# cy 3.9, r 2.2 of 16. The glyph keeps 3.125 px clear of its centre so the
# dot doesn't merge with the outline. The R sits left of the middle so its
# bowl and right ear stay outside that circle.
$dotX = 774.4; $dotY = 249.6; $gap = 200

# The R: the line of art\icon_small.svg at 0.88 of its size, as thick as
# the tile's outline. Its ears fill in at this size.
$letter = 'M336 745.2V371.5C336 327.5 337.8 297.5 350.1 292.2' +
    'C366 286.9 399.5 338 418.8 368H448.8' +
    'C470 338 507 286.9 524.6 290.4C540.5 294 552.8 345.1 556.3 386.5' +
    'A102.2 102.2 0 0 1 503.4 576H373H443.5' +
    'C478.8 671.2 540.5 745.2 609.2 745.2C670.9 745.2 700.8 706.4 681.5 664.1'

# Returns the outline of $line drawn with a round pen, as SVG path data.
function Get-Outline([Windows.Media.Geometry] $line) {
    $pen = New-Object Windows.Media.Pen ([Windows.Media.Brushes]::Black), $strokeWidth
    $pen.LineJoin = 'Round'; $pen.StartLineCap = 'Round'; $pen.EndLineCap = 'Round'
    $outline = $line.GetWidenedPathGeometry($pen, $tolerance, $absolute).
        GetOutlinedPathGeometry($tolerance, $absolute).
        GetFlattenedPathGeometry($tolerance, $absolute)
    $data = New-Object Text.StringBuilder
    foreach ($figure in $outline.Figures) {
        $points = @($figure.StartPoint) + @($figure.Segments | ForEach-Object {
            if ($_ -is [Windows.Media.PolyLineSegment]) { $_.Points } else { $_.Point }
        })
        $command = 'M'
        foreach ($point in $points) {
            [void]$data.Append($command +
                [Math]::Round($point.X, 1).ToString($culture) + ' ' +
                [Math]::Round($point.Y, 1).ToString($culture))
            $command = 'L'
        }
        [void]$data.Append('Z')
    }
    $data.ToString()
}

# Builds the tile's line. With $cut, it stops short of the dot.
function New-Tile([bool] $cut) {
    $points = $squircle
    if ($cut) {
        # Keep the points far enough from the dot that the round line caps
        # still leave the gap, starting just after it.
        $keep = $squircle | ForEach-Object {
            [Math]::Sqrt(($_.X - $dotX) * ($_.X - $dotX) + ($_.Y - $dotY) * ($_.Y - $dotY)) -gt ($gap + $strokeWidth / 2)
        }
        $start = 0
        for ($i = 0; $i -lt 360; $i++) {
            if ($keep[$i] -and -not $keep[($i + 359) % 360]) { $start = $i; break }
        }
        $points = for ($k = 0; $k -lt 360; $k++) {
            $i = ($start + $k) % 360
            if ($keep[$i]) { $squircle[$i] } else { break }
        }
    }
    $figure = New-Object Windows.Media.PathFigure
    $figure.StartPoint = $points[0]
    $figure.IsClosed = -not $cut
    $figure.Segments.Add((New-Object Windows.Media.PolyLineSegment ([Windows.Point[]]($points | Select-Object -Skip 1)), $true))
    $tile = New-Object Windows.Media.PathGeometry
    $tile.Figures.Add($figure)
    $tile
}

$r = Get-Outline ([Windows.Media.Geometry]::Parse($letter))
$whole = (Get-Outline (New-Tile $false)) + $r
$cut = (Get-Outline (New-Tile $true)) + $r
$dot = "cx=`"$dotX`" cy=`"$dotY`" r=`"140.8`""
$variants = [ordered]@{
    'tray_monochrome.svg' = @($whole, '')
    'tray_monochrome_attention.svg' = @($cut, "<circle class=`"error`" fill=`"#f23c34`" $dot/>")
    'tray_monochrome_mute.svg' = @($cut, "<circle fill=`"#888888`" $dot/>")
}
foreach ($name in $variants.Keys) {
    $data, $circle = $variants[$name]
    $svg = '<svg xmlns="http://www.w3.org/2000/svg" width="16" height="16" viewBox="0 0 1024 1024">' + "`r`n" +
        '  <!-- Written by Telegram/build/tray_icons.ps1. -->' + "`r`n" +
        "  <path fill=`"#FFFFFF`" fill-rule=`"evenodd`" d=`"$data`"/>`r`n"
    if ($circle) { $svg += "  $circle`r`n" }
    $svg += "</svg>`r`n"
    [IO.File]::WriteAllText((Join-Path $icons $name), $svg)
}

Write-Host "Tray icons written in $icons"
