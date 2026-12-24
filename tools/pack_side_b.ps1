# Encode the supplied 3:2 wordmark as a 4-bit LCD sprite. Run with PowerShell on Windows.
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName PresentationCore
$root = Split-Path $PSScriptRoot
$src = [Windows.Media.Imaging.BitmapFrame]::Create([uri](Resolve-Path "$root/assets/ion-side-b.png").Path)
$scaled = [Windows.Media.Imaging.TransformedBitmap]::new($src,[Windows.Media.ScaleTransform]::new(336.0/$src.PixelWidth,224.0/$src.PixelHeight))
$frame = [Windows.Media.Imaging.FormatConvertedBitmap]::new($scaled,[Windows.Media.PixelFormats]::Bgra32,$null,0)
$bytes = [byte[]]::new(240*84*4)
# Center the full horizontal lockup in the LCD viewport.
$frame.CopyPixels([Windows.Int32Rect]::new(48,70,240,84),$bytes,960,0)
$palette = 'ffffff','f0f5fa','e2ebf3','d0e1ef','bfd9ed','aacfe9','9ac4e3','8fb6d1','82abc6','77a0bc','6e95b0','638ba5','5a809b','4f7690','436b84','38627c'
$lines = [Collections.Generic.List[string]]::new()
$lines.Add('/* Packed by tools/pack_side_b.ps1. Two pixels per byte, high nibble first. */')
$lines.Add('static const uint16_t side_b_colors[16] = {')
$colors = foreach ($hex in $palette) {
    $col = [Windows.Media.ColorConverter]::ConvertFromString("#$hex")
    $lines.Add("    RGB($($col.R), $($col.G), $($col.B)),")
    $col
}
$lines.Add('};')
$lines.Add('static const uint8_t side_b_logo[84][120] = {')
for ($y=0; $y -lt 84; $y++) {
    $row = for ($x=0; $x -lt 240; $x++) {
        $i = 4*($y*240+$x)
        $best = 200000
        for ($p=0; $p -lt 16; $p++) {
            $dr = [int]$bytes[$i+2]-$colors[$p].R
            $dg = [int]$bytes[$i+1]-$colors[$p].G
            $db = [int]$bytes[$i]-$colors[$p].B
            $dist = $dr*$dr+$dg*$dg+$db*$db
            if ($dist -lt $best) { $best=$dist; $index=$p }
            if ($best -lt 10) { break }
        }
        if ($x%2) { '0x{0:x2}' -f ($high+$index) } else { $high = $index*16 }
    }
    $lines.Add('    {')
    for ($k=0; $k -lt 120; $k+=20) { $lines.Add('        '+($row[$k..($k+19)] -join ', ')+',') }
    $lines.Add('    },')
}
$lines.Add('};')
[IO.File]::WriteAllText("$root/firmware/src/app/splash_side_b.h",($lines -join [char]10)+[char]10)
