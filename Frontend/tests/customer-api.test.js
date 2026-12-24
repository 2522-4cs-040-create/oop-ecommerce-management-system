import test from 'node:test'
import assert from 'node:assert/strict'
import { mkdtempSync, readFileSync, writeFileSync, rmSync } from 'node:fs'
import { tmpdir } from 'node:os'
import { join } from 'node:path'
import { createServer } from 'vite'

test('C++ customer records survive restart and reject invalid checkouts', async () => {
  const folder = mkdtempSync(join(tmpdir(), 'usman-store-'))
  const file = join(folder, 'test.txt')
  process.env.CUSTOMER_STORE_PATH = file
  const server = await createServer({ server: { host: '127.0.0.1', port: 0, hmr: false } })
  try {
    await server.listen()
    const url = 'http://127.0.0.1:' + server.httpServer.address().port + '/api/customer'
    async function request(body, expected = 200) {
      const response = await fetch(url, body && {
        method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(body),
      })
      const data = await response.json()
      assert.equal(response.status, expected, data.error)
      return data
    }

    const initial = await request()
    const person = { action: 'customer', revision: initial.revision, name: 'Test', contact: 'test@example.com' }
    await request({ ...person, contact: 'bad' }, 400)
    const data = await request(person)
    await request({ ...person, revision: data.revision }, 400)
    const order = {
      action: 'order', revision: data.revision, customerId: data.customers.at(-1).id,
      method: 'Cash on Delivery', items: [{ id: 'P-101', quantity: 2 }, { id: 'P-102', quantity: 1 }],
    }
    for (const quantity of [-1, 0, 1.5, 13]) {
      await request({ ...order, items: [{ id: 'P-101', quantity }] }, 400)
    }
    await request({ ...order, items: [] }, 400)
    await request({ ...order, customerId: 999 }, 400)
    await request({ ...order, method: 'invalid' }, 400)
    assert.deepEqual(await request(), data)

    const saved = await request(order)
    assert.equal(saved.products[0].stock, 10)
    assert.equal(saved.products[1].stock, 7)
    assert.equal(saved.orders.reduce((sum, item) => sum + item.totalAmount, 0), 11800)
    assert.equal(saved.orders[0].paymentStatus, 'Pending')
    await request(order, 400)
    assert.deepEqual(await request(), saved)

    const truncated = readFileSync(file, 'utf8').split('END')[0]
    writeFileSync(file, truncated)
    await request(null, 500)
    assert.equal(readFileSync(file, 'utf8'), truncated)
  } finally {
    await server.close()
    rmSync(folder, { recursive: true })
  }
})
