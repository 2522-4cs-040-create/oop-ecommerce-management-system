import { useEffect, useState } from 'react'
import { CreditCard, FileText, Package, ShoppingCart, Store, Users } from 'lucide-react'
import './customer.css'

const currentRound = 4
const cartRound = 2

const screens = [
  ['Customer Records', Users, 2],
  ['Product Catalogue', Package, 2],
  ['Shopping Cart', ShoppingCart, cartRound],
  ['Order History', FileText, 3],
  ['Payment Records', CreditCard, 3],
]

const currency = new Intl.NumberFormat('en-PK', { maximumFractionDigits: 2 })
const price = amount => 'Rs. ' + currency.format(amount)
const customerIdLabel = id => 'C-' + id
const initials = name => name.split(/\s+/).slice(0, 2).map(word => word[0]).join('').toUpperCase()

async function requestRecords(body) {
  const response = await fetch('/api/customer', body ? {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify(body),
  } : {})
  const data = await response.json()
  if (!response.ok) throw new Error(data.error)
  return data
}

function getCartRows(cart, products) {
  return Object.entries(cart).map(([id, quantity]) => ({
    product: products.find(product => String(product.id) === id),
    id,
    quantity,
  }))
}

function Quantity({ name, value, max, onChange }) {
  return (
    <div className="ec-quantity">
      <button type="button" aria-label={'Decrease ' + name} disabled={value <= 1 || max < 1}
        onClick={() => onChange(value - 1)}>−</button>
      <output aria-label={'Quantity for ' + name}>{value}</output>
      <button type="button" aria-label={'Increase ' + name} disabled={value >= max}
        onClick={() => onChange(value + 1)}>+</button>
    </div>
  )
}

function Table({ headings, children }) {
  return (
    <div className="ec-table">
      <table>
        <thead><tr>{headings.map(heading => <th key={heading} scope="col">{heading}</th>)}</tr></thead>
        <tbody>{children}</tbody>
      </table>
    </div>
  )
}

function Empty({ title, children }) {
  return <div className="ec-empty"><h2>{title}</h2>{children}</div>
}

export default function CustomerPortal({ onBack }) {
  const [screen, setScreen] = useState('Customer Records')
  const [records, setRecords] = useState({ products: [], customers: [], orders: [] })
  const { products, customers, orders, revision } = records
  const [busy, setBusy] = useState(true)
  const [message, setMessage] = useState('')
  useEffect(() => {
    let active = true
    requestRecords()
      .then(data => { if (active) setRecords(data) })
      .catch(error => { if (active) setMessage(error.message) })
      .finally(() => { if (active) setBusy(false) })
    return () => { active = false }
  }, [])

  const [customerId, setCustomerId] = useState(null)
  const [search, setSearch] = useState('')
  const [quantities, setQuantities] = useState({})
  const [cart, setCart] = useState({})
  const [addingCustomer, setAddingCustomer] = useState(false)
  const [method, setMethod] = useState('Cash on Delivery')

  const customer = customers.find(person => person.id === customerId)
  const cartRows = getCartRows(cart, products)
  const itemCount = cartRows.reduce((total, row) => total + row.quantity, 0)
  const total = cartRows.reduce((sum, row) => sum + (row.product?.price ?? 0) * row.quantity, 0)
  const term = search.trim().toLowerCase()
  const foundProducts = products.filter(product =>
    product.id.toLowerCase().includes(term) || product.name.toLowerCase().includes(term)
  )
  const customerOrders = orders.filter(order => order.customerId === customerId)

  function openScreen(nextScreen) {
    setMessage('')
    setAddingCustomer(false)
    setScreen(nextScreen)
  }

  async function addCustomer(event) {
    event.preventDefault()
    const form = new FormData(event.currentTarget)
    const name = form.get('name').trim()
    const contact = form.get('contact').trim()
    if (!name || !contact) {
      setMessage('Enter a name and contact information.')
      return
    }

    const updated = await save({ action: 'customer', name, contact })
    if (updated) {
      setCustomerId(updated.customers.at(-1).id)
      setAddingCustomer(false)
      setMessage(name + ' was added and selected.')
    }
  }

  async function save(body) {
    if (busy) return
    setBusy(true)
    try {
      const data = await requestRecords({ ...body, revision })
      setRecords(data)
      return data
    } catch (error) {
      setMessage(error.message)
      try {
        setRecords(await requestRecords())
      } catch {
        setMessage(error.message + ' Check the C++ server and reload.')
      }
    } finally {
      setBusy(false)
    }
  }

  function addToCart(product) {
    const quantity = Object.hasOwn(quantities, product.id) ? quantities[product.id] : 1
    const newQuantity = (Object.hasOwn(cart, product.id) ? cart[product.id] : 0) + quantity
    if (newQuantity > product.stock) {
      setMessage('Only ' + product.stock + ' units of ' + product.name + ' are available.')
      return
    }

    setCart({ ...cart, [product.id]: newQuantity })
    setMessage(product.name + ' added to your cart.')
  }

  function removeFromCart(id) {
    const updated = { ...cart }
    delete updated[id]
    setCart(updated)
  }

  async function placeOrder() {
    if (currentRound < 4 || !customer || cartRows.length === 0) return
    const items = Object.entries(cart).map(([id, quantity]) => ({ id, quantity }))
    const updated = await save({ action: 'order', customerId, method, items })
    if (!updated) return
    const nextOrderId = updated.orders[0].checkoutId
    setCart({})
    setQuantities({})
    setMethod('Cash on Delivery')
    setScreen('Order History')
    setMessage('Order #' + nextOrderId + ' placed successfully.')
  }

  const payments = []
  for (const order of customerOrders) {
    if (!order.paymentMethod) continue
    const payment = payments.find(record => record.checkoutId === order.checkoutId)
    if (payment) {
      payment.total += order.totalAmount
    } else {
      payments.push({
        checkoutId: order.checkoutId,
        method: order.paymentMethod,
        status: order.paymentStatus,
        date: order.date,
        total: order.totalAmount,
      })
    }
  }

  return (
    <div className="ec-shell">
      <aside className="ec-sidebar">
        <div className="ec-brand"><span><Store size={20} /></span><div><strong>E-Commerce</strong><small>Management System</small></div></div>
        <button type="button" className="ec-nav" onClick={onBack}><Store size={17} /> Main Menu</button>
        <nav aria-label="Customer screens" inert={busy}>
          {screens.map(([name, Icon, round]) => (
            <button type="button" key={name} className="ec-nav" aria-current={screen === name ? 'page' : undefined}
              disabled={currentRound < round} title={currentRound < round ? 'Planned for Round ' + round : undefined}
              onClick={() => openScreen(name)}>
              <Icon size={18} /> {name}
              {name === 'Shopping Cart' && itemCount > 0 && <span className="ec-count">{itemCount}</span>}
            </button>
          ))}
        </nav>
      </aside>
      <div className="ec-content" inert={busy}>
        <header className="ec-header">
          <div><p className="ec-eyebrow">Customer Interface</p><h1>{screen}</h1></div>
          <div className="ec-profile">
            <span className="ec-avatar">{customer ? initials(customer.name) : '?'}</span>
            <div><small>Selected customer</small><strong>{customer ? customer.name : 'None selected'}</strong></div>
          </div>
        </header>
        <main className="ec-main">
          {busy && <p role="status">Loading records?</p>}
          {!busy && !revision && <button onClick={() => window.location.reload()}>Retry connection</button>}
          {message && <p className="ec-notice" role="status">{message}</p>}
          {screen === 'Customer Records' && (
            <>
              <div className="ec-section-head">
                <div><h2>Select a customer</h2><p>Choose a record for your shopping session.</p></div>
                <button type="button" className="ec-primary" disabled={!revision} onClick={() => setAddingCustomer(!addingCustomer)}>
                  {addingCustomer ? 'Cancel' : '+ Add Customer'}
                </button>
              </div>
              {!customer && <p className="ec-notice">Select a customer before placing an order.</p>}
              {addingCustomer && (
                <form className="ec-form" onSubmit={addCustomer}>
                  <label>Customer name<input name="name" required maxLength={80} /></label>
                  <label>Phone or email<input name="contact" required maxLength={100} /></label>
                  <button className="ec-primary">Save Customer</button>
                </form>
              )}
              <Table headings={['Customer ID', 'Customer Name', 'Contact Information', 'Select Customer']}>
                {customers.map(person => (
                  <tr key={person.id}>
                    <td className="ec-id">{customerIdLabel(person.id)}</td>
                    <td><span className="ec-person"><span className="ec-avatar">{initials(person.name)}</span><strong>{person.name}</strong></span></td>
                    <td>{person.contact}</td>
                    <td><button type="button" disabled={person.id === customerId} onClick={() => {
                      setCustomerId(person.id)
                      setMessage(person.name + ' selected.')
                    }}>{person.id === customerId ? 'Selected' : 'Select Customer'}</button></td>
                  </tr>
                ))}
              </Table>
            </>
          )}

          {screen === 'Product Catalogue' && (
            <>
              <div className="ec-section-head">
                <div><h2>Browse products</h2><p>{currentRound >= cartRound ? 'Choose a quantity and add available products to your cart.' : 'Search by product ID or name and check available stock.'}</p></div>
                <input type="search" aria-label="Search products" placeholder="Search by product ID or name"
                  value={search} onChange={event => setSearch(event.target.value)} />
              </div>
              {foundProducts.length === 0 && <Empty title="No products match your search" />}
              <div className="ec-grid">
                {foundProducts.map(product => (
                  <article className="ec-card" key={product.id}>
                    <div className="ec-product-band"><Package size={28} /><span>{product.category}</span></div>
                    <div className="ec-card-body">
                      <div className="ec-card-meta"><span className="ec-id">{product.id}</span>
                        <span className={'ec-stock' + (product.stock < 1 ? ' ec-out' : '')}>
                          {product.stock > 0 ? product.stock + ' available' : 'Out of stock'}
                        </span></div>
                      <h3>{product.name}</h3>
                      <strong className="ec-price">{price(product.price)}</strong>
                      {currentRound >= cartRound && <div className="ec-card-actions">
                        <Quantity name={product.name} value={Object.hasOwn(quantities, product.id) ? quantities[product.id] : 1} max={product.stock}
                          onChange={quantity => setQuantities({ ...quantities, [product.id]: quantity })} />
                        <button type="button" className="ec-primary" disabled={product.stock < 1}
                          onClick={() => addToCart(product)}>Add to Cart</button>
                      </div>}
                    </div>
                  </article>
                ))}
              </div>
            </>
          )}

          {screen === 'Shopping Cart' && (
            cartRows.length === 0 ? (
              <Empty title="Your shopping cart is empty">
                <button type="button" className="ec-primary" onClick={() => openScreen('Product Catalogue')}>Browse Products</button>
              </Empty>
            ) : (
              <div className="ec-cart-layout">
                <Table headings={['Product', 'Quantity', 'Subtotal', 'Action']}>
                  {cartRows.map(({ id, product, quantity }) => (
                    <tr key={id}>
                      <td><strong>{product?.name ?? id}</strong>
                        {(!product || quantity > product.stock) && <small className="ec-warn">Adjust quantity or remove</small>}</td>
                      <td><Quantity name={product?.name ?? id} value={quantity} max={product?.stock ?? 0}
                        onChange={value => setCart({ ...cart, [id]: value })} /></td>
                      <td>{product ? price(product.price * quantity) : 'Unavailable'}</td>
                      <td><button type="button" onClick={() => removeFromCart(id)}>Remove</button></td>
                    </tr>
                  ))}
                </Table>
                <section className="ec-summary">
                  <h2>Order summary</h2>
                  <div className="ec-total"><span>Total</span><strong>{price(total)}</strong></div>
                  <label>Payment method<select value={method} onChange={event => setMethod(event.target.value)}>
                    <option>Cash on Delivery</option><option>Card (demo)</option><option>Bank Transfer (demo)</option>
                  </select></label>
                  {customer ? <button type="button" className="ec-primary" disabled={currentRound < 4} onClick={placeOrder}>{currentRound < 4 ? 'Checkout planned for Round 4' : 'Place Order'}</button>
                    : <button type="button" onClick={() => openScreen('Customer Records')}>Select a customer to continue</button>}
                </section>
              </div>
            )
          )}

          {(screen === 'Order History' || screen === 'Payment Records') && !customer && (
            <Empty title="Select a customer first">
              <button type="button" className="ec-primary" onClick={() => openScreen('Customer Records')}>Go to Customer Records</button>
            </Empty>
          )}
          {screen === 'Order History' && customer && (
            customerOrders.length === 0 ? <Empty title="No orders yet" /> : (
              <Table headings={['Order', 'Product', 'Quantity', 'Subtotal', 'Status']}>
                {customerOrders.map(order => (
                  <tr key={order.orderId}><td className="ec-id">#{order.checkoutId ?? order.orderId}</td>
                    <td>{order.productName}</td>
                    <td>{order.quantity}</td><td>{price(order.totalAmount)}</td><td><span className="ec-stock">{order.status}</span></td></tr>
                ))}
              </Table>
            )
          )}
          {screen === 'Payment Records' && customer && (
            payments.length === 0 ? <Empty title="No payment records yet" /> : (
              <Table headings={['Order', 'Date', 'Method', 'Amount', 'Status']}>
                {payments.map(payment => (
                  <tr key={payment.checkoutId}><td className="ec-id">#{payment.checkoutId}</td>
                    <td>{new Date(payment.date).toLocaleDateString('en-PK')}</td><td>{payment.method}</td>
                    <td>{price(payment.total)}</td><td><span className="ec-stock">{payment.status}</span></td></tr>
                ))}
              </Table>
            )
          )}
        </main>
      </div>
    </div>
  )
}
