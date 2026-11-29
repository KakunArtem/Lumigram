# Renders the app icon from Resources\art\icon.svg and icon_small.svg into
# the PNG and ICO files in Resources\art, then rebuilds the Microsoft Store
# icons with uwp_assets.ps1. It also renders the icons people can pick in
# Settings > Chat Settings > App icon: each <name>.svg and <name>_small.svg
# in Resources\art\app_icons becomes <name>_256.png, <name>_256_no_margin.png
# and <name>.ico next to them. Run it again whenever the SVGs change:
#
#   powershell -ExecutionPolicy Bypass -File Telegram\build\app_icons.ps1
#
# With -ChoicesOnly it renders only the icons in Resources\art\app_icons.
#
# Microsoft Edge draws every size natively in one headless screenshot, so
# each size gets the browser's own anti-aliasing instead of a downscale.

param([switch] $ChoicesOnly)

$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.Drawing

$art = (Resolve-Path (Join-Path $PSScriptRoot '..\Resources\art')).Path
$choices = Join-Path $art 'app_icons'
$edge = @(
    "${env:ProgramFiles(x86)}\Microsoft\Edge\Application\msedge.exe",
    "$env:ProgramFiles\Microsoft\Edge\Application\msedge.exe"
) | Where-Object { Test-Path $_ } | Select-Object -First 1
if (-not $edge) { throw 'Microsoft Edge is needed to render the SVG icons.' }

# Where each size is drawn in the screenshot: the SVG (big or small), its
# size, and its position. "nomargin" is the large icon cropped to its tile,
# for logo_256_no_margin.png.
$allTiles = @(
    @{ Key = '1024'; Small = $false; Size = 1024; X = 0; Y = 0 },
    @{ Key = '512'; Small = $false; Size = 512; X = 1024; Y = 0 },
    @{ Key = '256'; Small = $false; Size = 256; X = 1536; Y = 0 },
    @{ Key = 'nomargin'; Small = $false; Size = 256; X = 1792; Y = 0; NoMargin = $true },
    @{ Key = '128'; Small = $false; Size = 128; X = 1536; Y = 256 },
    @{ Key = '96'; Small = $false; Size = 96; X = 1664; Y = 256 },
    @{ Key = '64'; Small = $false; Size = 64; X = 1760; Y = 256 },
    @{ Key = '48'; Small = $false; Size = 48; X = 1824; Y = 256 },
    @{ Key = '32'; Small = $true; Size = 32; X = 1872; Y = 256 },
    @{ Key = '24'; Small = $true; Size = 24; X = 1904; Y = 256 },
    @{ Key = '16'; Small = $true; Size = 16; X = 1928; Y = 256 }
)
$icoSizes = 16, 24, 32, 48, 64, 128, 256

# Draws one icon at every size in $tiles and returns the PNG bytes by key.
function Render-Sizes([string] $svg, [string] $small, $tiles) {
    $work = Join-Path ([IO.Path]::GetTempPath()) ('lumigram-icons-' + [Guid]::NewGuid())
    New-Item -ItemType Directory $work | Out-Null
    try {
        Copy-Item $svg (Join-Path $work 'big.svg')
        Copy-Item $small (Join-Path $work 'small.svg')

        # The tile spans 72..952 of 1024, so the no-margin version is drawn
        # 1024 / 880 larger and shifted to put the tile at the edges.
        $html = '<!doctype html><html><head><meta charset="utf-8"><style>' +
            'html,body{margin:0;background:transparent}' +
            'div{position:absolute;overflow:hidden}img{position:absolute;display:block}' +
            '</style></head><body>'
        foreach ($tile in $tiles) {
            $file = if ($tile.Small) { 'small.svg' } else { 'big.svg' }
            if ($tile.NoMargin) {
                $scaled = $tile.Size * 1024 / 880
                $shift = - 72 * $scaled / 1024
                $html += "<div style=`"left:$($tile.X)px;top:$($tile.Y)px;width:$($tile.Size)px;height:$($tile.Size)px`">" +
                    "<img src=`"$file`" style=`"left:${shift}px;top:${shift}px;width:${scaled}px;height:${scaled}px`"></div>"
            } else {
                $html += "<div style=`"left:$($tile.X)px;top:$($tile.Y)px;width:$($tile.Size)px;height:$($tile.Size)px`">" +
                    "<img src=`"$file`" style=`"left:0;top:0;width:$($tile.Size)px;height:$($tile.Size)px`"></div>"
            }
        }
        $html += '</body></html>'
        Set-Content (Join-Path $work 'icons.html') $html -Encoding utf8

        $shot = Join-Path $work 'icons.png'
        $page = 'file:///' + ((Join-Path $work 'icons.html') -replace '\\', '/')
        $process = Start-Process -FilePath $edge -PassThru -Wait -WindowStyle Hidden -ArgumentList @(
            '--headless=new', '--disable-gpu', '--hide-scrollbars',
            '--force-device-scale-factor=1', '--window-size=2048,1024',
            '--default-background-color=00000000',
            "--user-data-dir=$work\profile", "--screenshot=$shot", $page)
        if (-not (Test-Path $shot)) { throw "Edge didn't render $svg (exit code $($process.ExitCode))." }

        # Crops each size out of the screenshot.
        $sheet = [Drawing.Bitmap]::FromFile($shot)
        $png = @{}
        try {
            foreach ($tile in $tiles) {
                $rect = New-Object Drawing.Rectangle $tile.X, $tile.Y, $tile.Size, $tile.Size
                $bitmap = $sheet.Clone($rect, [Drawing.Imaging.PixelFormat]::Format32bppArgb)
                $stream = New-Object IO.MemoryStream
                $bitmap.Save($stream, [Drawing.Imaging.ImageFormat]::Png)
                $bitmap.Dispose()
                $png[$tile.Key] = $stream.ToArray()
            }
        } finally {
            $sheet.Dispose()
        }
        $png
    } finally {
        Remove-Item $work -Recurse -Force -ErrorAction SilentlyContinue
    }
}

# An ICO of PNG images at 16 to 256 px, for the exe and the shortcuts.
function Write-Ico($png, [string] $path) {
    $ico = New-Object IO.MemoryStream
    $writer = New-Object IO.BinaryWriter $ico
    $writer.Write([UInt16]0); $writer.Write([UInt16]1); $writer.Write([UInt16]$icoSizes.Count)
    $offset = 6 + 16 * $icoSizes.Count
    foreach ($size in $icoSizes) {
        $data = $png["$size"]
        $writer.Write([Byte]($size % 256)); $writer.Write([Byte]($size % 256))
        $writer.Write([Byte]0); $writer.Write([Byte]0)
        $writer.Write([UInt16]1); $writer.Write([UInt16]32)
        $writer.Write([UInt32]$data.Length); $writer.Write([UInt32]$offset)
        $offset += $data.Length
    }
    foreach ($size in $icoSizes) { $writer.Write($png["$size"]) }
    $writer.Flush()
    [IO.File]::WriteAllBytes($path, $ico.ToArray())
}

if (-not $ChoicesOnly) {
    $png = Render-Sizes (Join-Path $art 'icon.svg') (Join-Path $art 'icon_small.svg') $allTiles
    $files = [ordered]@{
        'icon16.png' = '16'; 'icon16@2x.png' = '32'
        'icon32.png' = '32'; 'icon32@2x.png' = '64'
        'icon48.png' = '48'; 'icon48@2x.png' = '96'
        'icon64.png' = '64'; 'icon64@2x.png' = '128'
        'icon128.png' = '128'; 'icon128@2x.png' = '256'
        'icon256.png' = '256'; 'icon256@2x.png' = '512'
        'icon512.png' = '512'; 'icon512@2x.png' = '1024'
        'icon_round512@2x.png' = '1024'
        'logo_256.png' = '256'; 'logo_256_no_margin.png' = 'nomargin'
    }
    foreach ($name in $files.Keys) {
        [IO.File]::WriteAllBytes((Join-Path $art $name), $png[$files[$name]])
    }
    Write-Ico $png (Join-Path $art 'icon256.ico')
    Write-Host "App icon rendered in $art"
}

$choiceTiles = $allTiles | Where-Object { $_.Key -ne '1024' -and $_.Key -ne '512' -and $_.Key -ne '96' }
Get-ChildItem $choices -Filter '*.svg' | Where-Object { $_.BaseName -notlike '*_small' } | ForEach-Object {
    $name = $_.BaseName
    $png = Render-Sizes $_.FullName (Join-Path $choices "${name}_small.svg") $choiceTiles
    [IO.File]::WriteAllBytes((Join-Path $choices "${name}_256.png"), $png['256'])
    [IO.File]::WriteAllBytes((Join-Path $choices "${name}_256_no_margin.png"), $png['nomargin'])
    Write-Ico $png (Join-Path $choices "$name.ico")
    Write-Host "App icon choice '$name' rendered"
}

if (-not $ChoicesOnly) {
    & (Join-Path $PSScriptRoot 'uwp_assets.ps1')
}
