import { spawnSync } from 'node:child_process'
import { fileURLToPath } from 'node:url'
import { join } from 'node:path'
import { mkdirSync } from 'node:fs'

const root = fileURLToPath(new URL('../', import.meta.url))
const methods = ['Cash on Delivery', 'Card (demo)', 'Bank Transfer (demo)']

// Convert the C++ text records into the Customer Portal's existing objects.
function decode(text) {
  const data = { customers: [], products: [], orders: [] }
  let customerId = 0
  let order
  for (const line of text.split(/\r?\n/)) {
    const [type, a, b, c, d, e, f] = line.split('\t')
    if (type === 'STORE2') data.revision = Number(a)
    if (type === 'C' || type === 'D') customerId++
    if (type === 'C') data.customers.push({ id: customerId, name: a, contact: b, phone: c, address: d })
    if (type === 'P') data.products.push({ id: a, name: b, category: c, price: Number(d), stock: Number(e) })
    if (type === 'O') {
      order = {
        checkoutId: Number(a), customerId: Number(b), date: Number(c) * 1000,
        paymentMethod: methods[Number(d) - 1], status: f,
        paymentStatus: d === '1' ? 'Pending' : 'Paid (demo)',
      }
    }
    if (type === 'O' && f === 'Cancelled') order.paymentStatus = d === '1' ? 'Cancelled' : 'Refunded (demo)'
    if (type === 'O' && f === 'Delivered' && d === '1') order.paymentStatus = 'Paid'
    if (type === 'I') data.orders.push({
      ...order, orderId: data.orders.length + 1, productName: a, productId: d,
      quantity: Number(b), totalAmount: Number(b) * Number(c),
    })
  }
  data.orders.reverse()
  return data
}

function encode(body) {
  const { action, revision, customerId, method, items, name, contact } = body
  const safe = value => typeof value === 'string' && value.trim() && !/[\r\n\t\0]/.test(value)
  if (!Number.isSafeInteger(revision)) return
  const { id, category, price, stock, phone = '', address = '', status } = body
  if (action === 'customer' || action === 'editCustomer') {
    if (!safe(name) || !safe(contact) || (phone !== '' && !safe(phone)) || (address !== '' && !safe(address))) return
    if (action === 'editCustomer' && !Number.isSafeInteger(id)) return
    const fields = [action, revision]
    if (action === 'editCustomer') fields.push(id)
    return [...fields, name.trim(), contact.trim(), phone.trim(), address.trim()]
  }
  if (action === 'deleteCustomer' && Number.isSafeInteger(id)) return [action, revision, id]
  if (action === 'status' && Number.isSafeInteger(id) && safe(status)) return [action, revision, id, status]
  if (action === 'deleteProduct' && safe(id)) return [action, revision, id]
  if (action === 'addProduct' || action === 'editProduct') {
    if (!safe(id) || !safe(name) || !safe(category) || !Number.isSafeInteger(price) || !Number.isSafeInteger(stock)) return
    return [action, revision, id.trim(), name.trim(), category.trim(), price, stock]
  }
  if (action !== 'order' || !Number.isSafeInteger(customerId) || !methods.includes(method)
    || !Array.isArray(items) || !items.length || items.length > 100) return
  const fields = [action, revision, customerId, methods.indexOf(method) + 1, items.length]
  for (const item of items) {
    if (!safe(item?.id) || !Number.isSafeInteger(item.quantity) || item.quantity < 1) return
    fields.push(item.id, item.quantity)
  }
  return fields
}

function install(server) {
  const build = join(root, 'build')
  mkdirSync(build, { recursive: true })
  const exe = join(build, 'customer-api-' + process.pid + '.exe')
  const file = process.env.CUSTOMER_STORE_PATH || join(root, 'customer-store.txt')
  const compiler = spawnSync('g++', ['-std=c++17', 'Backend/main.cpp', '-o', exe], { cwd: root, encoding: 'utf8' })
  if (compiler.status !== 0) throw new Error(compiler.stderr || 'Install g++ and add it to PATH.')

  server.middlewares.use('/api/customer', async (req, res) => {
    function send(status, data) {
      res.writeHead(status, { 'Content-Type': 'application/json', 'Cache-Control': 'no-store' })
      res.end(JSON.stringify(data))
    }
    if (!/^(localhost|127\.0\.0\.1|\[::1\])(:\d+)?$/i.test(req.headers.host)
      || (req.headers.origin && req.headers.origin !== 'http://' + req.headers.host))
      return send(403, { error: 'Use the local demo server.' })
    let fields = ['load']
    if (req.method === 'POST') {
      if (req.headers['content-type'] !== 'application/json') return send(415, { error: 'JSON required.' })
      try {
        let text = ''
        req.setEncoding('utf8')
        for await (const chunk of req) {
          text += chunk
          if (text.length > 32768) return send(413, { error: 'Request too large.' })
        }
        fields = encode(JSON.parse(text))
      } catch {
        fields = null
      }
      if (!fields) return send(400, { error: 'Invalid customer or order details.' })
    } else if (req.method !== 'GET') return send(405, { error: 'Use GET or POST.' })

    const result = spawnSync(exe, ['--api', file], {
      cwd: root, input: fields.join('\n') + '\n', encoding: 'utf8', timeout: 10000, maxBuffer: 4000000,
    })
    if (result.status !== 0) return send(result.status === 2 ? 400 : 500, {
      error: result.stderr?.trim() || 'C++ backend unavailable. Check records before retrying.',
    })
    send(200, decode(result.stdout))
  })
}

export default {
  name: 'customer-api',
  configureServer: install,
  configurePreviewServer: install,
}
