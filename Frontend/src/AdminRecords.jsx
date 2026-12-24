import { useState } from 'react'

const blank = { name: '', contact: '', phone: '', address: '' }
const button = 'rounded-md px-3 py-2 border border-zinc-200 hover:bg-zinc-100 cursor-pointer text-xs font-medium'
const card = 'bg-white border border-zinc-200 rounded-lg p-5'

export function Customers({ customers, save }) {
  const [person, setPerson] = useState(blank)
  const [query, setQuery] = useState('')
  async function submit(event) {
    event.preventDefault()
    const action = person.id ? 'editCustomer' : 'customer'
    if (await save({ ...person, action })) setPerson(blank)
  }
  const visible = customers.filter(c => ['C-' + c.id, c.name, c.contact, c.phone, c.address]
    .some(field => field.toLowerCase().includes(query.trim().toLowerCase())))
  return <div className="space-y-5 text-sm">
    <form className={card} onSubmit={submit}>
      <h2 className="font-semibold">{person.id ? 'Edit customer C-' + person.id : 'Add customer'}</h2>
      <div className="grid sm:grid-cols-2 gap-4 my-4">
        {Object.entries({name:'Customer name', contact:'Email or phone', phone:'Additional phone (optional)', address:'Address (optional)'}).map(([key, label]) =>
          <label className="text-xs" key={key}>{label}
            <input className="block mt-1 border border-zinc-200 rounded-md w-full p-2 text-sm"
              name={key} value={person[key]} maxLength={key === 'address' ? 160 : key === 'name' ? 80 : 100}
              required={key === 'name' || key === 'contact'}
              onChange={event => setPerson({...person, [key]:event.target.value})} />
          </label>)}
      </div>
      <button className="bg-zinc-950 text-white rounded-md px-4 py-2 text-xs cursor-pointer">{person.id ? 'Update customer' : 'Save customer'}</button>
      {person.id && <button className={button} type="button" onClick={() => setPerson(blank)}>Cancel</button>}
    </form>
    <section className={card}>
      <input placeholder="Search customers" value={query} onChange={e => setQuery(e.target.value)} className="p-2 border border-zinc-200 rounded-md mb-3" />
      {!visible.length && <p>No matching customers.</p>}
      {visible.map(c => <div key={c.id} className="border-t border-zinc-100 py-3 flex gap-3 items-center">
        <span className="text-xs text-zinc-500">C-{c.id}</span>
        <div className="flex-1 min-w-0 break-words"><strong>{c.name}</strong>
          <p className="text-xs text-zinc-600">{[c.contact,c.phone,c.address].filter(Boolean).join(' · ')}</p>
        </div>
        <button className={button} onClick={() => setPerson(c)}>Edit</button>
        <button className={button} onClick={async () => {
          if (confirm('Delete ' + c.name + '?') && await save({action:'deleteCustomer',id:c.id}) && person.id === c.id) setPerson(blank)
        }}>Delete</button>
      </div>)}
    </section>
  </div>
}

export function Reports({ orders, customers, products }) {
  const delivered = orders.filter(o => o.status === 'Delivered')
  const totals = new Map()
  for (const order of delivered) {
    for (const item of order.items) {
      const row = totals.get(item.productId) || {name:item.productName, qty:0, sales:0}
      row.qty += item.quantity
      row.sales += item.totalAmount
      totals.set(item.productId,row)
    }
  }
  const money = n => 'Rs. ' + n.toLocaleString('en-PK')
  const [billId, setBillId] = useState('')
  const bill = orders.find(o => String(o.orderId) === billId) || orders[0]
  const customer = customers.find(c => c.id === bill?.customerId)
  const exports = {
    products: products.map(p => [p.id,p.name,p.category,p.price,p.stock]),
    orders: orders.flatMap(o => o.items.map(i => [o.orderId,o.customerId,i.productId,i.quantity,i.totalAmount,o.status])),
  }
  return <div className="space-y-5 text-sm">
    <section className={card}>
      <h2 className="font-semibold">Delivered sales</h2>
      <p className="text-2xl font-semibold my-2">{money(delivered.reduce((sum,o) => sum + o.totalAmount,0))}</p>
      <p className="text-zinc-500 text-xs">{delivered.length} delivered · {orders.filter(o=>o.status==='Cancelled').length} cancelled · All dates</p>
      {[...totals].map(([id,row]) => <div key={id} className="flex justify-between border-t border-zinc-100 mt-3 pt-3">
        <span>{id} · {row.name} × {row.qty}</span><strong>{money(row.sales)}</strong>
      </div>)}
    </section>
    <section className={card}>
      <h2 className="font-semibold mb-3">Order bill</h2>
      {!bill ? <p>No orders yet.</p> : <>
        <select aria-label="Order number" className={button} value={bill.orderId} onChange={e => setBillId(e.target.value)}>
          {orders.map(o => <option key={o.orderId} value={o.orderId}>Order #{o.orderId}</option>)}
        </select>
        <p className="my-3">{customer?.name} · {new Date(bill.date).toLocaleDateString('en-PK')} · {bill.status}</p>
        {bill.items.map(i => <p key={i.orderId} className="flex justify-between py-2 border-t border-zinc-100">
          <span>{i.productName} × {i.quantity}</span><span>{money(i.totalAmount)}</span>
        </p>)}
        <p className="flex justify-between pt-3 font-semibold"><span>{bill.paymentMethod} · {bill.paymentStatus}</span>{money(bill.totalAmount)}</p>
      </>}
    </section>
    <div className="flex gap-2">{Object.entries(exports).map(([name,rows]) =>
      <a key={name} className={button} download={name+'.txt'} href={'data:text/plain;charset=utf-8,'+encodeURIComponent(rows.map(r=>r.join('|')).join('\n'))}>Export {name}.txt</a>)}</div>
  </div>
}
