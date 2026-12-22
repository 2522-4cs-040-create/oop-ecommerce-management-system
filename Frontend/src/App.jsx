import { useState } from 'react'
import AdminPortal from './AdminPortal'
import CustomerPortal from './CustomerPortal'
import './customer.css'

export default function App() {
  const [role, setRole] = useState('')

  if (role === 'customer') {
    return <CustomerPortal onBack={() => setRole('')} />
  }

  if (role === 'admin') {
    return (
      <>
        <div className="ec-role-bar">
          <button type="button" onClick={() => setRole('')}>← Main Menu</button>
        </div>
        <AdminPortal />
      </>
    )
  }

  return (
    <main className="ec-role">
      <div className="ec-role-content">
        <p className="ec-eyebrow">E-Commerce Management System</p>
        <h1>Choose your system role</h1>
        <div className="ec-role-options">
          <section>
            <h2>Administrator</h2>
            <p>Manage products, inventory, and orders.</p>
            <button type="button" onClick={() => setRole('admin')}>Continue as Admin</button>
          </section>
          <section>
            <h2>Customer</h2>
            <p>Browse products, place orders, and view payment records.</p>
            <button type="button" className="ec-primary" onClick={() => setRole('customer')}>Continue as Customer</button>
          </section>
        </div>
      </div>
    </main>
  )
}
