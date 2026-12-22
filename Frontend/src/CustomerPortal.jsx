import { useState } from 'react'
import { CreditCard, FileText, Package, ShoppingCart, Store, Users } from 'lucide-react'
import './customer.css'

const sampleProducts = [
  { id: 101, name: 'Mechanical Keyboard', category: 'Electronics', price: 8750, stock: 18 },
  { id: 102, name: 'Wireless Ergonomic Mouse', category: 'Electronics', price: 4200, stock: 34 },
  { id: 103, name: '27-inch IPS Monitor', category: 'Displays', price: 54000, stock: 6 },
  { id: 104, name: 'USB-C Docking Station', category: 'Accessories', price: 11500, stock: 12 },
  { id: 105, name: 'Laptop Stand Aluminum', category: 'Accessories', price: 3200, stock: 4 },
]

const sampleOrders = [
  { orderId: 501, customerId: 1, productId: 101, quantity: 2, totalAmount: 17500, status: 'Pending' },
  { orderId: 502, customerId: 2, productId: 103, quantity: 1, totalAmount: 54000, status: 'Shipped' },
  { orderId: 503, customerId: 3, productId: 102, quantity: 1, totalAmount: 4200, status: 'Delivered' },
  { orderId: 504, customerId: 1, productId: 104, quantity: 1, totalAmount: 11500, status: 'Cancelled' },
]

const sampleCustomers = [
  { id: 1, name: 'Ayesha Khan', contact: 'ayesha.khan@example.com' },
  { id: 2, name: 'Hamza Ali', contact: '+92 300 1234567' },
  { id: 3, name: 'Sara Ahmed', contact: 'sara.ahmed@example.com' },
]

const currentRound = 2

const screens = [
  ['Customer Records', Users, 2],
  ['Product Catalogue', Package, 2],
  ['Shopping Cart', ShoppingCart, 3],
  ['Order History', FileText, 3],
  ['Payment Records', CreditCard, 3],
]

const currency = new Intl.NumberFormat('en-PK', { maximumFractionDigits: 2 })
const price = amount => 'Rs. ' + currency.format(amount)
const productId = id => 'P-' + id
const customerIdLabel = id => 'C-' + id
const initials = name => name.split(/\s+/).slice(0, 2).map(word => word[0]).join('').toUpperCase()

function readRecords(key, defaults) {
  try {
    const records = JSON.parse(localStorage.getItem(key))
    return Array.isArray(records) ? records : defaults
  } catch {
    return defaults
  }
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
  const [products, setProducts] = useState(() => readRecords('ecom_products', sampleProducts))
  const [orders, setOrders] = useState(() => readRecords('ecom_orders', sampleOrders))
  const [customers, setCustomers] = useState(() => readRecords('ecom_customers', sampleCustomers))
  const [customerId, setCustomerId] = useState(null)
  const [search, setSearch] = useState('')
  const [quantities, setQuantities] = useState({})
  const [cart, setCart] = useState({})
  const [addingCustomer, setAddingCustomer] = useState(false)
  const [method, setMethod] = useState('Cash on Delivery')
  const [message, setMessage] = useState('')

  const customer = customers.find(person => person.id === customerId)
  const cartRows = getCartRows(cart, products)
  const itemCount = cartRows.reduce((total, row) => total + row.quantity, 0)
  const total = cartRows.reduce((sum, row) => sum + (row.product?.price ?? 0) * row.quantity, 0)
  const term = search.trim().toLowerCase()
  const foundProducts = products.filter(product =>
    productId(product.id).toLowerCase().includes(term) || product.name.toLowerCase().includes(term)
  )
  const customerOrders = orders.filter(order => order.customerId === customerId)

  function openScreen(nextScreen) {
    setMessage('')
    setAddingCustomer(false)
    setScreen(nextScreen)
  }

  function addCustomer(event) {
    event.preventDefault()
    const form = new FormData(event.currentTarget)
    const name = form.get('name').trim()
    const contact = form.get('contact').trim()
    if (!name || !contact) {
      setMessage('Enter a name and contact information.')
      return
    }

    const nextId = Math.max(0, ...customers.map(person => person.id)) + 1
    const updated = [...customers, { id: nextId, name, contact }]
    try {
      localStorage.setItem('ecom_customers', JSON.stringify(updated))
      setCustomers(updated)
      setCustomerId(nextId)
      setAddingCustomer(false)
      setMessage(name + ' was added and selected.')
    } catch {
      setMessage('The customer record could not be saved.')
    }
  }

  function addToCart(product) {
    const quantity = quantities[product.id] ?? 1
    const newQuantity = (cart[product.id] ?? 0) + quantity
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

  function placeOrder() {
    if (currentRound < 4 || !customer || cartRows.length === 0) return
    const latestProducts = readRecords('ecom_products', products)
    const latestOrders = readRecords('ecom_orders', orders)
    const rows = getCartRows(cart, latestProducts)
    if (rows.some(row => !row.product || row.quantity > row.product.stock)) {
      setProducts(latestProducts)
      setMessage('Stock changed. Update or remove the affected items before placing your order.')
      return
    }
    if (rows.some((row, index) => row.product.price !== cartRows[index].product?.price)) {
      setProducts(latestProducts)
      setMessage('Prices changed. Review the new total before placing your order.')
      return
    }

    const nextProducts = latestProducts.map(product => ({
      ...product,
      stock: product.stock - (cart[product.id] ?? 0),
    }))
    const nextOrderId = Math.max(500, ...latestOrders.map(order => order.orderId)) + 1
    const date = new Date().toISOString()
    const paymentStatus = method === 'Cash on Delivery' ? 'Pending' : 'Paid (demo)'

    // The existing Admin portal stores one row per product in an order.
    const newOrders = rows.map(({ product, quantity }, index) => ({
      orderId: nextOrderId + index,
      customerId,
      productId: product.id,
      productName: product.name,
      quantity,
      totalAmount: product.price * quantity,
      status: 'Pending',
      checkoutId: nextOrderId,
      date,
      paymentMethod: method,
      paymentStatus,
    }))
    const nextOrders = [...newOrders, ...latestOrders]

    try {
      localStorage.setItem('ecom_products', JSON.stringify(nextProducts))
      try {
        localStorage.setItem('ecom_orders', JSON.stringify(nextOrders))
      } catch (error) {
        localStorage.setItem('ecom_products', JSON.stringify(latestProducts))
        throw error
      }
    } catch {
      setMessage('The order could not be saved. Your cart is still available.')
      return
    }

    setProducts(nextProducts)
    setOrders(nextOrders)
    setCart({})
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
        <nav aria-label="Customer screens">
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
      <div className="ec-content">
        <header className="ec-header">
          <div><p className="ec-eyebrow">Customer Interface</p><h1>{screen}</h1></div>
          <div className="ec-profile">
            <span className="ec-avatar">{customer ? initials(customer.name) : '?'}</span>
            <div><small>Selected customer</small><strong>{customer ? customer.name : 'None selected'}</strong></div>
          </div>
        </header>
        <main className="ec-main">
          {message && <p className="ec-notice" role="status">{message}</p>}
          {screen === 'Customer Records' && (
            <>
              <div className="ec-section-head">
                <div><h2>Select a customer</h2><p>Choose a record for your shopping session.</p></div>
                <button type="button" className="ec-primary" onClick={() => setAddingCustomer(!addingCustomer)}>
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
                <div><h2>Browse products</h2><p>{currentRound >= 3 ? 'Choose a quantity and add available products to your cart.' : 'Search by product ID or name and check available stock.'}</p></div>
                <input type="search" aria-label="Search products" placeholder="Search by product ID or name"
                  value={search} onChange={event => setSearch(event.target.value)} />
              </div>
              {foundProducts.length === 0 && <Empty title="No products match your search" />}
              <div className="ec-grid">
                {foundProducts.map(product => (
                  <article className="ec-card" key={product.id}>
                    <div className="ec-product-band"><Package size={28} /><span>{product.category}</span></div>
                    <div className="ec-card-body">
                      <div className="ec-card-meta"><span className="ec-id">{productId(product.id)}</span>
                        <span className={'ec-stock' + (product.stock < 1 ? ' ec-out' : '')}>
                          {product.stock > 0 ? product.stock + ' available' : 'Out of stock'}
                        </span></div>
                      <h3>{product.name}</h3>
                      <strong className="ec-price">{price(product.price)}</strong>
                      {currentRound >= 3 && <div className="ec-card-actions">
                        <Quantity name={product.name} value={quantities[product.id] ?? 1} max={product.stock}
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
                      <td><strong>{product?.name ?? productId(id)}</strong>
                        {(!product || quantity > product.stock) && <small className="ec-warn">Adjust quantity or remove</small>}</td>
                      <td><Quantity name={product?.name ?? productId(id)} value={quantity} max={product?.stock ?? 0}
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
                    <td>{order.productName ?? products.find(product => product.id === order.productId)?.name ?? productId(order.productId)}</td>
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
