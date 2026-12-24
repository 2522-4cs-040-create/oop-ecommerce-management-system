export async function requestRecords(body) {
  const response = await fetch('/api/customer', body ? {
    method: 'POST',
    headers: { 'Content-Type': 'application/json' },
    body: JSON.stringify(body),
  } : {})
  const data = await response.json()
  if (!response.ok) throw new Error(data.error)
  return data
}

export function groupOrders(lines) {
  const groups = new Map()
  for (const line of lines) {
    if (!groups.has(line.checkoutId)) groups.set(line.checkoutId, {
      ...line, orderId: line.checkoutId, items: [], totalAmount: 0, quantity: 0,
    })
    const order = groups.get(line.checkoutId)
    order.items.push(line)
    order.totalAmount += line.totalAmount
    order.quantity += line.quantity
  }
  return [...groups.values()]
}
