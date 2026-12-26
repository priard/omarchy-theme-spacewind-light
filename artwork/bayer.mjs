// Take one full-color frame at its final pixel dimensions and replace every
// pixel with one of 32 colors. Never resize after laying down the pattern.
import { execFileSync } from 'node:child_process'
import { mkdirSync, renameSync, rmSync } from 'node:fs'
import { dirname } from 'node:path'

const colors = [
  '142437', '26354a', '3a4b67', '506379', '718493', '9cb9bc', 'c7d7cc', 'fcfbee',
  '173b73', '2357ad', '3076d6', '549bea', '76c4ef', 'a4dbef', 'c4d2f3', 'e2def6',
  '104447', '146363', '238785', '58b6ad', '234d38', '45734a', '76a251', 'b5c966',
  '633e4b', '983e37', 'cf4c34', 'f18646', 'fabb38', 'ffc18a', 'fce5b5', 'ba89ae'
].map(hex => parseInt(hex, 16))
const palette = colors.map(c => [c >> 16, (c >> 8) & 255, c & 255])

// For each RGB555 bin, start with the closest color. Choose a second one
// by projecting onto each candidate line, penalizing noisy, high-contrast
// pairs. Store the number of cells out of 64 that need the second color.
function makeTable() {
  const table = new Uint8Array(32768 * 3)
  for (let bin = 0; bin < 32768; bin++) {
    const r = (bin >> 10) * 8 + 4
    const g = ((bin >> 5) & 31) * 8 + 4
    const b = (bin & 31) * 8 + 4
    let a = 0, cost = Infinity
    for (const [i, c] of palette.entries()) {
      const error = 2 * (r-c[0])**2 + 3 * (g-c[1])**2 + (b-c[2])**2
      if (error < cost) { a = i; cost = error }
    }
    const first = palette[a]
    const dr = r-first[0], dg = g-first[1], db = b-first[2]
    let other = a, ratio = 0
    for (const [j, c] of palette.entries()) {
      if (j === a) continue
      const x = c[0]-first[0], y = c[1]-first[1], z = c[2]-first[2]
      const d = 2*x*x + 3*y*y + z*z
      const t = Math.max(0, Math.min(1, (2*dr*x + 3*dg*y + db*z)/d))
      const score = 2*(dr-t*x)**2 + 3*(dg-t*y)**2 + (db-t*z)**2 + .13*t*(1-t)*d
      if (score < cost) { cost = score; other = j; ratio = t }
    }
    table.set([a, other, Math.round(64*ratio)], bin*3)
  }
  return table
}

function rank(x, y) {
  let n = 0
  for (let i = 0; i < 3; i++) {
    n = n*4 + 2*((x^y)&1) + (y&1)
    x >>= 1
    y >>= 1
  }
  return n
}

function dither(rgb, width, height) {
  const table = makeTable()
  const pitch = Math.min(width, height) >= 2000 ? 2 : 1
  const side = 8 * pitch
  const pattern = Uint8Array.from({ length: side * side }, (_, n) =>
    rank(Math.floor((n % side) / pitch), Math.floor(n / (side * pitch))))
  for (let y = 0, i = 0; y < height; y++) {
    const row = y % side * side
    for (let x = 0; x < width; x++, i += 3) {
      const bin = ((rgb[i] >> 3) * 1024 + (rgb[i+1] >> 3) * 32 + (rgb[i+2] >> 3)) * 3
      const cell = pattern[row + (x % side)]
      const color = palette[table[bin + (cell < table[bin+2] ? 1 : 0)]]
      rgb[i] = color[0]
      rgb[i+1] = color[1]
      rgb[i+2] = color[2]
    }
  }
}

function read(path, size) {
  const pixels = execFileSync('magick', [path, '-depth', '8', 'rgb:-'], { maxBuffer: size + 65536 })
  if (pixels.length !== size) throw Error('Wrong pixel count in ' + path)
  return pixels
}

function check(rgb, path) {
  const seen = new Set()
  for (let i = 0; i < rgb.length; i += 3) {
    seen.add((rgb[i] << 16) | (rgb[i+1] << 8) | rgb[i+2])
    if (seen.size > 32) break
  }
  // A tighter crop may omit an ink. All three full panoramas use all 32.
  if (seen.size < 2 || [...seen].some(c => !colors.includes(c)) ||
      (w === 7680 && h === 2160 && seen.size !== colors.length)) {
    throw Error('Wrong palette in ' + path)
  }
}

const [source, dimensions, output] = process.argv.slice(2)
if (!/^\d+x\d+$/.test(dimensions) || !output) throw Error('Expected source or --check, dimensions and output')
const [w, h] = dimensions.split('x').map(Number)
const size = w * h * 3
if (source === '--check') {
  check(read(output, size), output)
} else {
  const rgb = read(source, size)
  dither(rgb, w, h)
  mkdirSync(dirname(output), { recursive: true })
  const temp = output + '.' + process.pid + '.webp'
  try {
    execFileSync('magick', ['-size', dimensions, '-depth', '8', 'rgb:-',
      '-strip', '-define', 'webp:lossless=true', '-define', 'webp:method=4', temp], { input: rgb })
    const decoded = read(temp, size)
    if (!decoded.equals(rgb)) throw Error('WebP changed the pixel values in ' + output)
    check(decoded, output)
    renameSync(temp, output)
  } finally {
    rmSync(temp, { force: true })
  }
}
