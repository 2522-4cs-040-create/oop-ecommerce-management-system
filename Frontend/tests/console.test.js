import test from 'node:test'
import assert from 'node:assert/strict'
import { spawnSync } from 'node:child_process'
import { mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs'
import { tmpdir } from 'node:os'
import { join } from 'node:path'
import { fileURLToPath } from 'node:url'

const root = fileURLToPath(new URL('../../', import.meta.url))

function compile(t, source) {
  const folder = mkdtempSync(join(tmpdir(), 'ecommerce-console-'))
  t.after(() => rmSync(folder, { recursive: true }))
  const exe = join(folder, 'console.exe')
  const build = spawnSync('g++', ['-std=c++17', '-Wall', '-Wextra', '-pedantic', source, '-o', exe],
    { cwd: root, encoding: 'utf8' })
  assert.equal(build.status, 0, build.stderr)
  function run(input, expected = 0) {
    const result = spawnSync(exe, [], { cwd: folder, input: input + '\n', encoding: 'utf8', timeout: 10000 })
    assert.equal(result.status, expected, result.stderr)
    return result.stdout + result.stderr
  }
  return { folder, run }
}

test('Salik Round 1 saves CRUD, handles duplicate IDs and preserves a bad file', t => {
  const { folder, run } = compile(t, 'Round 1 Salik.cpp')
  assert.match(run('3\nC-7\nAli Khan\nali@example.com\n0'), /Customer added/)
  assert.match(run('3\nC-7\n0'), /already exists/)
  assert.match(run('2\nC-7\n0'), /Ali Khan/)
  assert.match(run('4\nC-7\nSara Ali\nsara@example.com\n0'), /Customer updated/)
  assert.match(run('1\n0'), /Sara Ali/)
  assert.match(run('5\nC-7\n0'), /Customer deleted/)
  assert.match(run('1\n0'), /No customers yet/)
  const path = join(folder, 'customers.txt')
  writeFileSync(path, 'incomplete')
  assert.match(run('0', 1), /Could not load/)
  assert.equal(readFileSync(path, 'utf8'), 'incomplete')
})

test('Integrated console reports, inheritance and dynamic cart lifetime', t => {
  const { run, folder } = compile(t, 'Backend/main.cpp')
  const sale = '6\nP-101\n1\n11\n1\n'
  run('2\n10\n1\n' + sale.repeat(3) + '0\n1\n8\n501\nDelivered\n0\n0')
  const path = join(folder, 'customer-store.txt')
  const before = readFileSync(path, 'utf8')
  const report = run('1\n7\n15\n16\n16\n0\n0')
  for (const line of [
    'Order #501 | C-1 | Ayesha Khan', 'P-101 | Stock: 9',
    'Pending orders (oldest first): #502 #503', 'Latest orders: #503 #502 #501',
    'C-1 | Delivered: 1 | Rs. 4500', 'Reference: Salik | Store manager',
    'Base copy: Salik | Staff', 'Shallow view: 5', 'Deep copy: 2', 'Moved quantity: 2',
    'Live carts: 3', 'OOP demo #2',
  ]) assert.ok(report.includes(line), line)
  assert.equal(report.match(/Live carts after destructors: 0/g)?.length, 2)
  assert.equal(readFileSync(path, 'utf8'), before)
})

test('Usman standalone cart can place and reload an order', t => {
  const { run } = compile(t, 'Round1_Usman.cpp')
  assert.match(run('10\n1\n6\nP-102\n2\n11\n1\n0'), /Order #501 placed/)
  assert.match(run('10\n1\n12\n0'), /Rs. 5600/)
})
