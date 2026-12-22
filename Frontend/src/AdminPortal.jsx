import React, { useState, useEffect } from "react";

const DEFAULT_CUSTOMERS = [
  { id: 1, name: "Ali Khan", email: "ali@email.com", phone: "0300-1234567", address: "Karachi" },
  { id: 2, name: "Sara Ahmed", email: "sara@email.com", phone: "0321-7654321", address: "Lahore" },
];

export default function AdminPortal() {
  const [activeTab, setActiveTab] = useState("customers");
  const [customers, setCustomers] = useState(() => {
    const saved = localStorage.getItem("ecommerce_customers");
    return saved ? JSON.parse(saved) : DEFAULT_CUSTOMERS;
  });

  const [formData, setFormData] = useState({
    id: "",
    name: "",
    email: "",
    phone: "",
    address: "",
  });
  const [isEditing, setIsEditing] = useState(false);
  const [message, setMessage] = useState("");

  useEffect(() => {
    localStorage.setItem("ecommerce_customers", JSON.stringify(customers));
  }, [customers]);

  const showMessage = (msg) => {
    setMessage(msg);
    setTimeout(() => setMessage(""), 3000);
  };

  const handleChange = (e) => {
    setFormData({ ...formData, [e.target.name]: e.target.value });
  };

  const handleSubmit = (e) => {
    e.preventDefault();
    if (!formData.id || !formData.name || !formData.email) {
      showMessage("Please fill ID, Name, and Email.");
      return;
    }

    if (isEditing) {
      setCustomers(
        customers.map((c) =>
          String(c.id) === String(formData.id) ? { ...formData, id: Number(formData.id) } : c
        )
      );
      showMessage("Customer record updated successfully!");
      setIsEditing(false);
    } else {
      const exists = customers.some((c) => String(c.id) === String(formData.id));
      if (exists) {
        showMessage("Error: Customer ID already exists!");
        return;
      }
      setCustomers([...customers, { ...formData, id: Number(formData.id) }]);
      showMessage("Customer record added successfully!");
    }

    setFormData({ id: "", name: "", email: "", phone: "", address: "" });
  };

  const handleEdit = (customer) => {
    setFormData(customer);
    setIsEditing(true);
    setActiveTab("customers");
  };

  const handleDelete = (id) => {
    if (window.confirm(`Delete Customer ID ${id}?`)) {
      setCustomers(customers.filter((c) => c.id !== id));
      showMessage("Customer record deleted!");
    }
  };

  const handleCancelEdit = () => {
    setIsEditing(false);
    setFormData({ id: "", name: "", email: "", phone: "", address: "" });
  };

  return (
    <div style={styles.container}>
      {/* Sidebar */}
      <aside style={styles.sidebar}>
        <h2 style={styles.brand}>Admin Portal</h2>
        <p style={styles.subBrand}>E-Commerce OOP Project</p>

        <div style={styles.sectionLabel}>WORKING MODULES</div>
        <button
          style={activeTab === "customers" ? styles.activeBtn : styles.navBtn}
          onClick={() => setActiveTab("customers")}
        >
          Customer Records
        </button>
        <button
          style={activeTab === "profile" ? styles.activeBtn : styles.navBtn}
          onClick={() => setActiveTab("profile")}
        >
          Admin Profile
        </button>

        <div style={styles.sectionLabel}>PENDING MODULES</div>
        <button
          style={activeTab === "products" ? styles.activeBtn : styles.navBtn}
          onClick={() => setActiveTab("products")}
        >
          Manage Products <span style={styles.badge}>Coming Soon</span>
        </button>
        <button
          style={activeTab === "orders" ? styles.activeBtn : styles.navBtn}
          onClick={() => setActiveTab("orders")}
        >
          Orders & Billing <span style={styles.badge}>Coming Soon</span>
        </button>
        <button
          style={activeTab === "reports" ? styles.activeBtn : styles.navBtn}
          onClick={() => setActiveTab("reports")}
        >
          Sales Reports <span style={styles.badge}>Coming Soon</span>
        </button>
      </aside>

      {/* Main Content */}
      <main style={styles.main}>
        {message && <div style={styles.alert}>{message}</div>}

        {/* WORKING: Customer Records CRUD */}
        {activeTab === "customers" && (
          <div>
            <h1 style={styles.heading}>Customer Records Management</h1>
            <p style={styles.desc}>
              Matches C++ Backend (<code>CustomerManager</code> CRUD + File Persistence).
            </p>

            {/* Form */}
            <form onSubmit={handleSubmit} style={styles.card}>
              <h3 style={{ marginTop: 0 }}>
                {isEditing ? "Update Customer Record" : "Add New Customer Record"}
              </h3>
              <div style={styles.grid}>
                <input
                  style={styles.input}
                  type="number"
                  name="id"
                  placeholder="Customer ID"
                  value={formData.id}
                  onChange={handleChange}
                  disabled={isEditing}
                  required
                />
                <input
                  style={styles.input}
                  type="text"
                  name="name"
                  placeholder="Full Name"
                  value={formData.name}
                  onChange={handleChange}
                  required
                />
                <input
                  style={styles.input}
                  type="email"
                  name="email"
                  placeholder="Email Address"
                  value={formData.email}
                  onChange={handleChange}
                  required
                />
                <input
                  style={styles.input}
                  type="text"
                  name="phone"
                  placeholder="Phone (e.g. 0300-1234567)"
                  value={formData.phone}
                  onChange={handleChange}
                />
                <input
                  style={styles.input}
                  type="text"
                  name="address"
                  placeholder="City / Address"
                  value={formData.address}
                  onChange={handleChange}
                />
              </div>
              <div style={{ marginTop: "12px", display: "flex", gap: "10px" }}>
                <button type="submit" style={styles.primaryBtn}>
                  {isEditing ? "Update Customer" : "Add Customer"}
                </button>
                {isEditing && (
                  <button type="button" onClick={handleCancelEdit} style={styles.secondaryBtn}>
                    Cancel
                  </button>
                )}
              </div>
            </form>

            {/* Table */}
            <div style={styles.card}>
              <h3 style={{ marginTop: 0 }}>
                All Customers ({customers.length})
              </h3>
              {customers.length === 0 ? (
                <p>No customer records found.</p>
              ) : (
                <div style={{ overflowX: "auto" }}>
                  <table style={styles.table}>
                    <thead>
                      <tr>
                        <th style={styles.th}>ID</th>
                        <th style={styles.th}>Name</th>
                        <th style={styles.th}>Email</th>
                        <th style={styles.th}>Phone</th>
                        <th style={styles.th}>Address</th>
                        <th style={styles.th}>Actions</th>
                      </tr>
                    </thead>
                    <tbody>
                      {customers.map((c) => (
                        <tr key={c.id}>
                          <td style={styles.td}>{c.id}</td>
                          <td style={styles.td}>{c.name}</td>
                          <td style={styles.td}>{c.email}</td>
                          <td style={styles.td}>{c.phone}</td>
                          <td style={styles.td}>{c.address}</td>
                          <td style={styles.td}>
                            <button onClick={() => handleEdit(c)} style={styles.editBtn}>
                              Edit
                            </button>
                            <button onClick={() => handleDelete(c.id)} style={styles.deleteBtn}>
                              Delete
                            </button>
                          </td>
                        </tr>
                      ))}
                    </tbody>
                  </table>
                </div>
              )}
            </div>
          </div>
        )}

        {/* WORKING: Admin Profile */}
        {activeTab === "profile" && (
          <div style={styles.card}>
            <h1 style={styles.heading}>Admin Profile</h1>
            <p><strong>ID:</strong> 100</p>
            <p><strong>Name:</strong> Salik</p>
            <p><strong>Email:</strong> admin@store.com</p>
            <p><strong>Role:</strong> Administrator</p>
            <p><strong>Department:</strong> Management</p>
          </div>
        )}

        {/* PENDING MODULES */}
        {(activeTab === "products" || activeTab === "orders" || activeTab === "reports") && (
          <div style={styles.pendingCard}>
            <span style={styles.pendingBadge}>PENDING - NEXT PHASE</span>
            <h1 style={{ marginTop: "12px" }}>
              {activeTab === "products" && "Manage Products Module"}
              {activeTab === "orders" && "Manage Orders & Billing"}
              {activeTab === "reports" && "Sales Reports & Analytics"}
            </h1>
            <p style={{ color: "#475569", maxWidth: "500px", margin: "10px auto" }}>
              Ye module abhi implement nahi hua hai. Current phase mein sirf{" "}
              <strong>User, Admin, Customer Classes, Customer CRUD</strong> aur{" "}
              <strong>File Handling</strong> complete kiye gaye hain.
            </p>
          </div>
        )}
      </main>
    </div>
  );
}

const styles = {
  container: {
    display: "flex",
    minHeight: "100vh",
    fontFamily: "system-ui, -apple-system, sans-serif",
    backgroundColor: "#f1f5f9",
    color: "#0f172a",
  },
  sidebar: {
    width: "260px",
    backgroundColor: "#0f172a",
    color: "#fff",
    padding: "24px 16px",
    display: "flex",
    flexDirection: "column",
    gap: "8px",
  },
  brand: { margin: 0, fontSize: "22px" },
  subBrand: { margin: "0 0 20px 0", fontSize: "12px", color: "#94a3b8" },
  sectionLabel: {
    fontSize: "11px",
    color: "#94a3b8",
    marginTop: "16px",
    marginBottom: "4px",
    letterSpacing: "0.05em",
  },
  navBtn: {
    display: "flex",
    justifyContent: "space-between",
    alignItems: "center",
    padding: "10px 12px",
    backgroundColor: "transparent",
    color: "#cbd5e1",
    border: "none",
    borderRadius: "6px",
    cursor: "pointer",
    textAlign: "left",
    fontSize: "14px",
  },
  activeBtn: {
    display: "flex",
    justifyContent: "space-between",
    alignItems: "center",
    padding: "10px 12px",
    backgroundColor: "#2563eb",
    color: "#fff",
    border: "none",
    borderRadius: "6px",
    cursor: "pointer",
    textAlign: "left",
    fontSize: "14px",
    fontWeight: "600",
  },
  badge: {
    fontSize: "10px",
    backgroundColor: "#f59e0b",
    color: "#0f172a",
    padding: "2px 6px",
    borderRadius: "10px",
    fontWeight: "600",
  },
  main: { flex: 1, padding: "28px" },
  heading: { margin: "0 0 6px 0", fontSize: "26px" },
  desc: { margin: "0 0 20px 0", color: "#475569", fontSize: "14px" },
  alert: {
    padding: "10px 14px",
    backgroundColor: "#dcfce7",
    color: "#166534",
    borderRadius: "6px",
    marginBottom: "16px",
    fontWeight: "500",
  },
  card: {
    backgroundColor: "#fff",
    padding: "20px",
    borderRadius: "10px",
    boxShadow: "0 1px 3px rgba(0,0,0,0.08)",
    marginBottom: "20px",
  },
  grid: {
    display: "grid",
    gridTemplateColumns: "repeat(auto-fit, minmax(180px, 1fr))",
    gap: "10px",
  },
  input: {
    padding: "9px 12px",
    border: "1px solid #cbd5e1",
    borderRadius: "6px",
    fontSize: "14px",
  },
  primaryBtn: {
    padding: "9px 16px",
    backgroundColor: "#2563eb",
    color: "#fff",
    border: "none",
    borderRadius: "6px",
    cursor: "pointer",
    fontWeight: "600",
  },
  secondaryBtn: {
    padding: "9px 16px",
    backgroundColor: "#e2e8f0",
    color: "#0f172a",
    border: "none",
    borderRadius: "6px",
    cursor: "pointer",
  },
  table: { width: "100%", borderCollapse: "collapse", fontSize: "14px" },
  th: {
    textAlign: "left",
    padding: "10px",
    borderBottom: "2px solid #e2e8f0",
    backgroundColor: "#f8fafc",
  },
  td: { padding: "10px", borderBottom: "1px solid #e2e8f0" },
  editBtn: {
    padding: "4px 10px",
    marginRight: "6px",
    backgroundColor: "#eab308",
    color: "#fff",
    border: "none",
    borderRadius: "4px",
    cursor: "pointer",
    fontSize: "12px",
  },
  deleteBtn: {
    padding: "4px 10px",
    backgroundColor: "#ef4444",
    color: "#fff",
    border: "none",
    borderRadius: "4px",
    cursor: "pointer",
    fontSize: "12px",
  },
  pendingCard: {
    backgroundColor: "#fff",
    padding: "48px 24px",
    borderRadius: "10px",
    textAlign: "center",
    boxShadow: "0 1px 3px rgba(0,0,0,0.08)",
  },
  pendingBadge: {
    display: "inline-block",
    backgroundColor: "#fef3c7",
    color: "#b45309",
    padding: "6px 12px",
    borderRadius: "20px",
    fontSize: "12px",
    fontWeight: "700",
  },
};