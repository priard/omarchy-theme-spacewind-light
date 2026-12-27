// Run after render.sh. The picker creates a 16:9 thumbnail, crops it to
// 768 x 475 logical pixels and masks 28 pixels from two opposing corners.
import { execFileSync as run } from 'node:child_process'
import { mkdirSync, readFileSync as read, writeFileSync as write } from 'node:fs'
import { chdir } from 'node:process'
import { fileURLToPath } from 'node:url'

chdir(fileURLToPath(new URL('../', import.meta.url)))
const dir = 'build/picker'
mkdirSync(dir, { recursive: true })
const colors = Object.fromEntries([...read('colors.toml', 'utf8')
  .matchAll(/^(\w+) = "(#[0-9a-f]{6})"/gm)].map(([,key,color]) => [key,color]))
const mark = read('artwork/mark.svg', 'utf8').replace(/<svg[^>]*>|<\/svg>/g, '')
const swatches = ['blue','accent','bright_green','selection','yellow','orange','red']
  .map((key,i) => `<rect x="${164+48*i}" y="710" width="43" height="28" fill="${colors[key]}"/>`).join('')
const source = 'build/continuous/3840x2880/1-wind-post.webp'
run('magick', [source, '-resize', '816x612', dir+'/art.png'])
run(process.execPath, ['artwork/bayer.mjs', dir+'/art.png', '816x612', dir+'/indexed.webp'])
run('magick', [dir+'/indexed.webp', dir+'/frame.png'])

// Visible area is x = 70..1466 before skew. Keep the title, mark, swatches
// and illustration inside x = 150..1386 even at the narrowest corners.
const svg = `<svg xmlns="http://www.w3.org/2000/svg" xmlns:xlink="http://www.w3.org/1999/xlink"
    width="1536" height="864" viewBox="0 0 1536 864">
  <defs>
    <pattern id="airmail" width="128" height="24" patternUnits="userSpaceOnUse">
      <path d="M4 24L28 0h36L40 24Z" fill="${colors.splash_accent}"/>
      <path d="M68 24L92 0h36l-24 24Z" fill="${colors.accent}"/>
    </pattern>
  </defs>
  <rect width="1536" height="864" fill="${colors.background}"/>
  <rect width="1536" height="24" fill="url(#airmail)"/>
  <rect y="840" width="1536" height="24" fill="url(#airmail)"/>
  <g transform="translate(160 122) scale(.71)">${mark}</g>
  <text x="268" y="160" fill="${colors.accent}" font-family="Inter" font-size="26"
        font-weight="700" letter-spacing="4">OMARCHY</text>
  <path d="M164 206H495" stroke="#90ada1" stroke-width="2"/>
  <g font-family="Source Serif 4 Display" font-size="133" font-weight="600" letter-spacing="-4">
    <text x="158" y="351" fill="${colors.foreground}">Space</text>
    <text x="160" y="480" fill="${colors.accent}">Wind</text>
    <text x="160" y="609" fill="${colors.splash_accent}" font-style="italic">Light</text>
  </g>
  ${swatches}
  <rect x="538" y="112" width="844" height="640" fill="none" stroke="#90ada1" stroke-width="2"/>
  <image x="552" y="126" width="816" height="612" xlink:href="frame.png"/>
</svg>`
write(dir+'/preview.svg', svg)
run('rsvg-convert', [dir+'/preview.svg', '-o', 'preview.png'])
