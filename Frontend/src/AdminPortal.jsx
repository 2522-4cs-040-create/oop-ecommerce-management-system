import React, { useState, useEffect, useMemo } from 'react';
import {
  LayoutDashboard,
  Package,
  ShoppingCart,
  RefreshCw,
  UserCheck,
  Plus,
  Search,
  Trash2,
  Pencil,
  X,
  Lock,
  AlertCircle,
  CheckCircle2,
  ArrowUpDown,
  Download,
  Upload,
  RotateCcw,
} from 'lucide-react';

const INITIAL_PRODUCTS = [
  { id: 101, name: 'Mechanical Keyboard', category: 'Electronics', price: 8750, stock: 18 },
  { id: 102, name: 'Wireless Ergonomic Mouse', category: 'Electronics', price: 4200, stock: 34 },
  { id: 103, name: '27-inch IPS Monitor', category: 'Displays', price: 54000, stock: 6 },
  { id: 104, name: 'USB-C Docking Station', category: 'Accessories', price: 11500, stock: 12 },
  { id: 105, name: 'Laptop Stand Aluminum', category: 'Accessories', price: 3200, stock: 4 },
];

const INITIAL_ORDERS = [
  { orderId: 501, customerId: 1, productId: 101, quantity: 2, totalAmount: 17500, status: 'Pending' },
  { orderId: 502, customerId: 2, productId: 103, quantity: 1, totalAmount: 54000, status: 'Shipped' },
  { orderId: 503, customerId: 3, productId: 102, quantity: 1, totalAmount: 4200, status: 'Delivered' },
  { orderId: 504, customerId: 1, productId: 104, quantity: 1, totalAmount: 11500, status: 'Cancelled' },
];

const ORDER_STATUSES = ['Pending', 'Shipped', 'Delivered', 'Cancelled'];

const STATUS_BADGE = {
  Pending: 'bg-amber-50 text-amber-700 border-amber-200',
  Shipped: 'bg-sky-50 text-sky-700 border-sky-200',
  Delivered: 'bg-emerald-50 text-emerald-700 border-emerald-200',
  Cancelled: 'bg-zinc-100 text-zinc-600 border-zinc-200',
};

const formatPKR = (amount) =>
  new Intl.NumberFormat('en-PK', {
    style: 'currency',
    currency: 'PKR',
    maximumFractionDigits: 0,
  }).format(Number(amount) || 0);

const parseProductsTxt = (text) => {
  const lines = text.split('\n').map((l) => l.trim()).filter(Boolean);
  const parsed = [];
  for (const line of lines) {
    const parts = line.split('|');
    if (parts.length !== 5) continue;
    const id = parseInt(parts[0], 10);
    const name = parts[1].trim();
    const category = parts[2].trim();
    const price = parseFloat(parts[3]);
    const stock = parseInt(parts[4], 10);
    if (!Number.isNaN(id) && name && !Number.isNaN(price) && !Number.isNaN(stock)) {
      parsed.push({ id, name, category, price, stock });
    }
  }
  return parsed;
};

const parseOrdersTxt = (text) => {
  const lines = text.split('\n').map((l) => l.trim()).filter(Boolean);
  const parsed = [];
  for (const line of lines) {
    const parts = line.split('|');
    if (parts.length !== 6) continue;
    const orderId = parseInt(parts[0], 10);
    const customerId = parseInt(parts[1], 10);
    const productId = parseInt(parts[2], 10);
    const quantity = parseInt(parts[3], 10);
    const totalAmount = parseFloat(parts[4]);
    const status = parts[5].trim();
    if (
      !Number.isNaN(orderId) &&
      !Number.isNaN(customerId) &&
      !Number.isNaN(productId) &&
      !Number.isNaN(quantity) &&
      !Number.isNaN(totalAmount) &&
      ORDER_STATUSES.includes(status)
    ) {
      parsed.push({ orderId, customerId, productId, quantity, totalAmount, status });
    }
  }
  return parsed;
};

const serializeProductsTxt = (products) =>
  products.map((p) => `${p.id}|${p.name}|${p.category}|${p.price}|${p.stock}`).join('\n');

const serializeOrdersTxt = (orders) =>
  orders
    .map((o) => `${o.orderId}|${o.customerId}|${o.productId}|${o.quantity}|${o.totalAmount}|${o.status}`)
    .join('\n');

export default function AdminPortal() {
  const [activeTab, setActiveTab] = useState('overview');

  const [products, setProducts] = useState(() => {
    try {
      const saved = localStorage.getItem('ecom_products');
      return saved ? JSON.parse(saved) : INITIAL_PRODUCTS;
    } catch {
      return INITIAL_PRODUCTS;
    }
  });

  const [orders, setOrders] = useState(() => {
    try {
      const saved = localStorage.getItem('ecom_orders');
      return saved ? JSON.parse(saved) : INITIAL_ORDERS;
    } catch {
      return INITIAL_ORDERS;
    }
  });

  const [searchQuery, setSearchQuery] = useState('');
  const [sortBy, setSortBy] = useState('id-asc');
  const [statusFilter, setStatusFilter] = useState('All');

  const [drawerOpen, setDrawerOpen] = useState(false);
  const [editingId, setEditingId] = useState(null);
  const [formState, setFormState] = useState({
    id: '',
    name: '',
    category: '',
    price: '',
    stock: '',
  });
  const [formError, setFormError] = useState('');

  const [productsTxtInput, setProductsTxtInput] = useState('');
  const [ordersTxtInput, setOrdersTxtInput] = useState('');
  const [toast, setToast] = useState(null);

  useEffect(() => {
    localStorage.setItem('ecom_products', JSON.stringify(products));
  }, [products]);

  useEffect(() => {
    localStorage.setItem('ecom_orders', JSON.stringify(orders));
  }, [orders]);

  useEffect(() => {
    setProductsTxtInput(serializeProductsTxt(products));
  }, [products]);

  useEffect(() => {
    setOrdersTxtInput(serializeOrdersTxt(orders));
  }, [orders]);

  const showToast = (type, message) => {
    setToast({ type, message });
    setTimeout(() => {
      setToast((prev) => (prev && prev.message === message ? null : prev));
    }, 3800);
  };

  // FR-04 Active Order Protection lookup
  const getActiveOrderForProduct = (productId) =>
    orders.find(
      (o) =>
        o.productId === productId &&
        (o.status === 'Pending' || o.status === 'Shipped')
    );

  const filteredProducts = useMemo(() => {
    const q = searchQuery.trim().toLowerCase();
    const list = products.filter(
      (p) =>
        !q ||
        String(p.id).includes(q) ||
        p.name.toLowerCase().includes(q) ||
        p.category.toLowerCase().includes(q)
    );
    return [...list].sort((a, b) => {
      if (sortBy === 'price-asc') return a.price - b.price;
      if (sortBy === 'price-desc') return b.price - a.price;
      if (sortBy === 'name-asc') return a.name.localeCompare(b.name);
      if (sortBy === 'stock-asc') return a.stock - b.stock;
      return a.id - b.id;
    });
  }, [products, searchQuery, sortBy]);

  const filteredOrders = useMemo(() => {
    if (statusFilter === 'All') return orders;
    return orders.filter((o) => o.status === statusFilter);
  }, [orders, statusFilter]);

  const metrics = useMemo(() => {
    const totalRevenue = orders
      .filter((o) => o.status !== 'Cancelled')
      .reduce((acc, o) => acc + o.totalAmount, 0);
    const activeOrders = orders.filter(
      (o) => o.status === 'Pending' || o.status === 'Shipped'
    ).length;
    const lowStockCount = products.filter((p) => p.stock <= 6).length;
    const inventoryValue = products.reduce((acc, p) => acc + p.price * p.stock, 0);
    return { totalRevenue, activeOrders, lowStockCount, inventoryValue };
  }, [products, orders]);

  const openAddDrawer = () => {
    setEditingId(null);
    const nextId = products.length ? Math.max(...products.map((p) => p.id)) + 1 : 101;
    setFormState({ id: String(nextId), name: '', category: 'Electronics', price: '', stock: '' });
    setFormError('');
    setDrawerOpen(true);
  };

  const openEditDrawer = (product) => {
    setEditingId(product.id);
    setFormState({
      id: String(product.id),
      name: product.name,
      category: product.category,
      price: String(product.price),
      stock: String(product.stock),
    });
    setFormError('');
    setDrawerOpen(true);
  };

  const handleSaveProduct = (e) => {
    e.preventDefault();
    const id = parseInt(formState.id, 10);
    const name = formState.name.trim();
    const category = formState.category.trim();
    const price = parseFloat(formState.price);
    const stock = parseInt(formState.stock, 10);

    if (Number.isNaN(id) || id <= 0) return setFormError('Product ID must be a positive integer.');
    if (!name) return setFormError('Product name is required.');
    if (!category) return setFormError('Category is required.');
    if (Number.isNaN(price) || price < 0) return setFormError('Price must be 0 or greater.');
    if (Number.isNaN(stock) || stock < 0) return setFormError('Stock quantity must be 0 or greater.');

    if (editingId === null) {
      if (products.some((p) => p.id === id)) {
        return setFormError(`Product ID ${id} already exists.`);
      }
      setProducts((prev) => [...prev, { id, name, category, price, stock }]);
      showToast('success', `Added product #${id} (${name}).`);
    } else {
      setProducts((prev) =>
        prev.map((p) => (p.id === editingId ? { ...p, name, category, price, stock } : p))
      );
      showToast('success', `Updated product #${editingId}.`);
    }
    setDrawerOpen(false);
  };

  const handleDeleteProduct = (product) => {
    const blockingOrder = getActiveOrderForProduct(product.id);
    if (blockingOrder) {
      showToast(
        'error',
        `Cannot delete #${product.id}: linked to active Order #${blockingOrder.orderId} (${blockingOrder.status}).`
      );
      return;
    }
    setProducts((prev) => prev.filter((p) => p.id !== product.id));
    showToast('success', `Deleted product #${product.id} (${product.name}).`);
  };

  const handleUpdateOrderStatus = (orderId, newStatus) => {
    setOrders((prev) =>
      prev.map((o) => (o.orderId === orderId ? { ...o, status: newStatus } : o))
    );
    showToast('success', `Order #${orderId} updated to ${newStatus}.`);
  };

  const handleImportProducts = () => {
    const parsed = parseProductsTxt(productsTxtInput);
    if (!parsed.length) {
      showToast('error', 'No valid lines found. Format: id|name|category|price|stock');
      return;
    }
    setProducts(parsed);
    showToast('success', `Imported ${parsed.length} products from products.txt format.`);
  };

  const handleImportOrders = () => {
    const parsed = parseOrdersTxt(ordersTxtInput);
    if (!parsed.length) {
      showToast('error', 'No valid lines found. Format: orderId|customerId|productId|qty|total|status');
      return;
    }
    setOrders(parsed);
    showToast('success', `Imported ${parsed.length} orders from orders.txt format.`);
  };

  const copyToClipboard = async (text, label) => {
    try {
      await navigator.clipboard.writeText(text);
      showToast('success', `Copied ${label} to clipboard.`);
    } catch {
      showToast('error', 'Clipboard copy failed. Please select and copy manually.');
    }
  };

  const handleResetDemo = () => {
    setProducts(INITIAL_PRODUCTS);
    setOrders(INITIAL_ORDERS);
    showToast('success', 'Restored default sample dataset.');
  };

  const navItems = [
    { id: 'overview', label: 'Overview', icon: LayoutDashboard },
    { id: 'products', label: 'Products', icon: Package, count: products.length },
    { id: 'orders', label: 'Orders', icon: ShoppingCart, count: orders.length },
    { id: 'sync', label: 'Data Sync (.txt)', icon: RefreshCw },
    { id: 'profile', label: 'Admin Profile', icon: UserCheck },
  ];

  return (
    <div className="min-h-screen bg-[#FAFAFA] text-zinc-900 font-sans antialiased flex">
      {/* Sidebar */}
      <aside className="w-60 shrink-0 bg-white border-r border-zinc-200 flex flex-col">
        <div className="h-14 px-5 flex items-center gap-2.5 border-b border-zinc-200">
          <div className="w-7 h-7 rounded-md bg-zinc-950 text-white flex items-center justify-center text-xs font-semibold tracking-tight">
            EC
          </div>
          <div>
            <div className="text-sm font-semibold tracking-tight text-zinc-950 leading-none">
              CommerceOS
            </div>
            <div className="text-[11px] text-zinc-500 mt-0.5 leading-none">
              Admin Console
            </div>
          </div>
        </div>

        <nav className="flex-1 p-3 space-y-0.5">
          {navItems.map((item) => {
            const Icon = item.icon;
            const active = activeTab === item.id;
            return (
              <button
                key={item.id}
                onClick={() => setActiveTab(item.id)}
                className={`w-full flex items-center justify-between px-3 py-2 rounded-md text-sm transition-colors cursor-pointer ${
                  active
                    ? 'bg-zinc-950 text-white font-medium'
                    : 'text-zinc-600 hover:bg-zinc-100 hover:text-zinc-950'
                }`}
              >
                <span className="flex items-center gap-2.5">
                  <Icon className="w-4 h-4" />
                  {item.label}
                </span>
                {typeof item.count === 'number' && (
                  <span
                    className={`text-[11px] tabular-nums px-1.5 py-0.5 rounded ${
                      active ? 'bg-zinc-800 text-zinc-200' : 'bg-zinc-100 text-zinc-600'
                    }`}
                  >
                    {item.count}
                  </span>
                )}
              </button>
            );
          })}
        </nav>

        <div className="p-3 border-t border-zinc-200">
          <button
            onClick={handleResetDemo}
            className="w-full flex items-center justify-center gap-2 px-3 py-1.5 rounded-md border border-zinc-200 text-xs font-medium text-zinc-600 hover:bg-zinc-50 hover:text-zinc-950 transition-colors cursor-pointer"
          >
            <RotateCcw className="w-3.5 h-3.5" />
            Reset Sample Data
          </button>
        </div>
      </aside>

      {/* Main Content */}
      <div className="flex-1 flex flex-col min-w-0">
        {/* Top Bar */}
        <header className="h-14 bg-white border-b border-zinc-200 px-6 flex items-center justify-between">
          <div>
            <h1 className="text-sm font-semibold text-zinc-950 capitalize tracking-tight">
              {navItems.find((n) => n.id === activeTab)?.label}
            </h1>
          </div>
          <div className="flex items-center gap-3">
            <span className="inline-flex items-center gap-1.5 px-2 py-1 rounded border border-zinc-200 bg-zinc-50 text-[11px] font-medium text-zinc-600">
              <span className="w-1.5 h-1.5 rounded-full bg-emerald-500" />
              C++ MVC Schema Synced
            </span>
            {activeTab === 'products' && (
              <button
                onClick={openAddDrawer}
                className="inline-flex items-center gap-1.5 px-3 py-1.5 rounded-md bg-zinc-950 text-white text-xs font-medium hover:bg-zinc-800 transition-colors cursor-pointer"
              >
                <Plus className="w-3.5 h-3.5" />
                Add Product
              </button>
            )}
          </div>
        </header>

        <main className="flex-1 p-6 max-w-6xl w-full mx-auto">
          {/* OVERVIEW */}
          {activeTab === 'overview' && (
            <div className="space-y-6">
              <div className="grid grid-cols-1 sm:grid-cols-2 lg:grid-cols-4 gap-4">
                <div className="bg-white border border-zinc-200 rounded-lg p-4">
                  <div className="text-xs font-medium text-zinc-500">Order Revenue</div>
                  <div className="text-2xl font-semibold tracking-tight tabular-nums text-zinc-950 mt-1.5">
                    {formatPKR(metrics.totalRevenue)}
                  </div>
                  <div className="text-[11px] text-zinc-500 mt-1">Excludes cancelled orders</div>
                </div>
                <div className="bg-white border border-zinc-200 rounded-lg p-4">
                  <div className="text-xs font-medium text-zinc-500">Active Orders</div>
                  <div className="text-2xl font-semibold tracking-tight tabular-nums text-zinc-950 mt-1.5">
                    {metrics.activeOrders}
                  </div>
                  <div className="text-[11px] text-zinc-500 mt-1">Pending or shipped</div>
                </div>
                <div className="bg-white border border-zinc-200 rounded-lg p-4">
                  <div className="text-xs font-medium text-zinc-500">Inventory Value</div>
                  <div className="text-2xl font-semibold tracking-tight tabular-nums text-zinc-950 mt-1.5">
                    {formatPKR(metrics.inventoryValue)}
                  </div>
                  <div className="text-[11px] text-zinc-500 mt-1 tabular-nums">
                    Across {products.length} SKUs
                  </div>
                </div>
                <div className="bg-white border border-zinc-200 rounded-lg p-4">
                  <div className="text-xs font-medium text-zinc-500">Low Stock Alerts</div>
                  <div className="text-2xl font-semibold tracking-tight tabular-nums text-zinc-950 mt-1.5">
                    {metrics.lowStockCount}
                  </div>
                  <div className="text-[11px] text-zinc-500 mt-1">6 units or fewer</div>
                </div>
              </div>

              <div className="grid grid-cols-1 lg:grid-cols-2 gap-4">
                <div className="bg-white border border-zinc-200 rounded-lg">
                  <div className="px-4 py-3 border-b border-zinc-200 flex items-center justify-between">
                    <h2 className="text-xs font-semibold text-zinc-950">Recent Orders</h2>
                    <button
                      onClick={() => setActiveTab('orders')}
                      className="text-xs text-zinc-500 hover:text-zinc-950 cursor-pointer"
                    >
                      View all
                    </button>
                  </div>
                  <div className="divide-y divide-zinc-100">
                    {orders.slice(0, 5).map((o) => (
                      <div key={o.orderId} className="px-4 py-2.5 flex items-center justify-between text-xs">
                        <div>
                          <span className="font-medium text-zinc-950 tabular-nums">#{o.orderId}</span>
                          <span className="text-zinc-500 ml-2 tabular-nums">
                            Product #{o.productId} · Qty {o.quantity}
                          </span>
                        </div>
                        <div className="flex items-center gap-3">
                          <span className="font-medium tabular-nums text-zinc-900">
                            {formatPKR(o.totalAmount)}
                          </span>
                          <span
                            className={`px-2 py-0.5 rounded border text-[11px] font-medium ${STATUS_BADGE[o.status]}`}
                          >
                            {o.status}
                          </span>
                        </div>
                      </div>
                    ))}
                  </div>
                </div>

                <div className="bg-white border border-zinc-200 rounded-lg">
                  <div className="px-4 py-3 border-b border-zinc-200 flex items-center justify-between">
                    <h2 className="text-xs font-semibold text-zinc-950">FR-04 Protected Products</h2>
                    <span className="text-[11px] text-zinc-500">Active order lock</span>
                  </div>
                  <div className="divide-y divide-zinc-100">
                    {products.map((p) => {
                      const activeOrder = getActiveOrderForProduct(p.id);
                      if (!activeOrder) return null;
                      return (
                        <div key={p.id} className="px-4 py-2.5 flex items-center justify-between text-xs">
                          <div className="flex items-center gap-2">
                            <Lock className="w-3.5 h-3.5 text-zinc-400" />
                            <span className="font-medium text-zinc-950">{p.name}</span>
                            <span className="text-zinc-400 tabular-nums">#{p.id}</span>
                          </div>
                          <span className="text-[11px] text-zinc-600 tabular-nums">
                            Order #{activeOrder.orderId} ({activeOrder.status})
                          </span>
                        </div>
                      );
                    })}
                    {products.every((p) => !getActiveOrderForProduct(p.id)) && (
                      <div className="px-4 py-6 text-center text-xs text-zinc-500">
                        No products are currently locked by active orders.
                      </div>
                    )}
                  </div>
                </div>
              </div>
            </div>
          )}

          {/* PRODUCTS */}
          {activeTab === 'products' && (
            <div className="space-y-4">
              <div className="flex flex-col sm:flex-row sm:items-center justify-between gap-3">
                <div className="relative flex-1 max-w-sm">
                  <Search className="w-4 h-4 text-zinc-400 absolute left-3 top-1/2 -translate-y-1/2" />
                  <input
                    type="text"
                    value={searchQuery}
                    onChange={(e) => setSearchQuery(e.target.value)}
                    placeholder="Search by ID, name, or category..."
                    className="w-full pl-9 pr-3 py-1.5 bg-white border border-zinc-200 rounded-md text-sm focus:outline-none focus:ring-1 focus:ring-zinc-950"
                  />
                </div>
                <div className="flex items-center gap-2">
                  <ArrowUpDown className="w-3.5 h-3.5 text-zinc-400" />
                  <select
                    value={sortBy}
                    onChange={(e) => setSortBy(e.target.value)}
                    className="bg-white border border-zinc-200 rounded-md px-2.5 py-1.5 text-xs font-medium text-zinc-700 focus:outline-none focus:ring-1 focus:ring-zinc-950"
                  >
                    <option value="id-asc">Sort: ID (Ascending)</option>
                    <option value="price-asc">Sort: Price (Low to High)</option>
                    <option value="price-desc">Sort: Price (High to Low)</option>
                    <option value="name-asc">Sort: Name (A–Z)</option>
                    <option value="stock-asc">Sort: Stock (Lowest first)</option>
                  </select>
                </div>
              </div>

              <div className="bg-white border border-zinc-200 rounded-lg overflow-hidden">
                <table className="w-full text-left border-collapse">
                  <thead>
                    <tr className="border-b border-zinc-200 bg-zinc-50 text-[11px] font-semibold text-zinc-500 uppercase tracking-wider">
                      <th className="py-2.5 px-4">ID</th>
                      <th className="py-2.5 px-4">Product</th>
                      <th className="py-2.5 px-4">Category</th>
                      <th className="py-2.5 px-4 text-right">Price</th>
                      <th className="py-2.5 px-4 text-right">Stock</th>
                      <th className="py-2.5 px-4">Delete Status</th>
                      <th className="py-2.5 px-4 text-right">Actions</th>
                    </tr>
                  </thead>
                  <tbody className="divide-y divide-zinc-100 text-sm">
                    {filteredProducts.map((p) => {
                      const blockingOrder = getActiveOrderForProduct(p.id);
                      return (
                        <tr key={p.id} className="hover:bg-zinc-50/70 transition-colors">
                          <td className="py-2.5 px-4 font-mono text-xs text-zinc-500 tabular-nums">
                            {p.id}
                          </td>
                          <td className="py-2.5 px-4 font-medium text-zinc-950">{p.name}</td>
                          <td className="py-2.5 px-4 text-zinc-600 text-xs">{p.category}</td>
                          <td className="py-2.5 px-4 text-right tabular-nums text-zinc-900">
                            {formatPKR(p.price)}
                          </td>
                          <td className="py-2.5 px-4 text-right tabular-nums">
                            <span
                              className={`text-xs font-medium ${
                                p.stock <= 6 ? 'text-amber-700' : 'text-zinc-700'
                              }`}
                            >
                              {p.stock}
                            </span>
                          </td>
                          <td className="py-2.5 px-4">
                            {blockingOrder ? (
                              <span className="inline-flex items-center gap-1 px-2 py-0.5 rounded bg-zinc-100 border border-zinc-200 text-[11px] font-medium text-zinc-700 tabular-nums">
                                <Lock className="w-3 h-3" />
                                Order #{blockingOrder.orderId}
                              </span>
                            ) : (
                              <span className="text-[11px] text-zinc-400">Unlocked</span>
                            )}
                          </td>
                          <td className="py-2.5 px-4 text-right">
                            <div className="inline-flex items-center gap-1">
                              <button
                                onClick={() => openEditDrawer(p)}
                                title="Edit product"
                                className="p-1.5 rounded hover:bg-zinc-100 text-zinc-500 hover:text-zinc-950 cursor-pointer"
                              >
                                <Pencil className="w-3.5 h-3.5" />
                              </button>
                              <button
                                onClick={() => handleDeleteProduct(p)}
                                title={
                                  blockingOrder
                                    ? `Locked by Order #${blockingOrder.orderId}`
                                    : 'Delete product'
                                }
                                className={`p-1.5 rounded cursor-pointer ${
                                  blockingOrder
                                    ? 'text-zinc-300 hover:bg-red-50 hover:text-red-600'
                                    : 'text-zinc-500 hover:bg-red-50 hover:text-red-600'
                                }`}
                              >
                                <Trash2 className="w-3.5 h-3.5" />
                              </button>
                            </div>
                          </td>
                        </tr>
                      );
                    })}
                    {filteredProducts.length === 0 && (
                      <tr>
                        <td colSpan={7} className="py-8 text-center text-xs text-zinc-500">
                          No products match your search.
                        </td>
                      </tr>
                    )}
                  </tbody>
                </table>
              </div>
            </div>
          )}

          {/* ORDERS */}
          {activeTab === 'orders' && (
            <div className="space-y-4">
              <div className="flex items-center gap-2">
                {['All', ...ORDER_STATUSES].map((st) => (
                  <button
                    key={st}
                    onClick={() => setStatusFilter(st)}
                    className={`px-3 py-1.5 rounded-md text-xs font-medium border transition-colors cursor-pointer ${
                      statusFilter === st
                        ? 'bg-zinc-950 text-white border-zinc-950'
                        : 'bg-white text-zinc-600 border-zinc-200 hover:text-zinc-950'
                    }`}
                  >
                    {st}
                  </button>
                ))}
              </div>

              <div className="bg-white border border-zinc-200 rounded-lg overflow-hidden">
                <table className="w-full text-left border-collapse">
                  <thead>
                    <tr className="border-b border-zinc-200 bg-zinc-50 text-[11px] font-semibold text-zinc-500 uppercase tracking-wider">
                      <th className="py-2.5 px-4">Order ID</th>
                      <th className="py-2.5 px-4">Customer ID</th>
                      <th className="py-2.5 px-4">Product</th>
                      <th className="py-2.5 px-4 text-right">Qty</th>
                      <th className="py-2.5 px-4 text-right">Total</th>
                      <th className="py-2.5 px-4">Status</th>
                    </tr>
                  </thead>
                  <tbody className="divide-y divide-zinc-100 text-sm">
                    {filteredOrders.map((o) => {
                      const prod = products.find((p) => p.id === o.productId);
                      return (
                        <tr key={o.orderId} className="hover:bg-zinc-50/70">
                          <td className="py-2.5 px-4 font-mono text-xs text-zinc-900 tabular-nums">
                            #{o.orderId}
                          </td>
                          <td className="py-2.5 px-4 text-xs text-zinc-600 tabular-nums">
                            C-{o.customerId}
                          </td>
                          <td className="py-2.5 px-4 text-xs">
                            <span className="font-medium text-zinc-950">
                              {prod ? prod.name : 'Removed Product'}
                            </span>
                            <span className="text-zinc-400 ml-1.5 tabular-nums">#{o.productId}</span>
                          </td>
                          <td className="py-2.5 px-4 text-right text-xs tabular-nums text-zinc-700">
                            {o.quantity}
                          </td>
                          <td className="py-2.5 px-4 text-right text-xs font-medium tabular-nums text-zinc-950">
                            {formatPKR(o.totalAmount)}
                          </td>
                          <td className="py-2.5 px-4">
                            <select
                              value={o.status}
                              onChange={(e) => handleUpdateOrderStatus(o.orderId, e.target.value)}
                              className={`px-2 py-1 rounded border text-[11px] font-medium focus:outline-none cursor-pointer ${STATUS_BADGE[o.status]}`}
                            >
                              {ORDER_STATUSES.map((st) => (
                                <option key={st} value={st} className="bg-white text-zinc-900">
                                  {st}
                                </option>
                              ))}
                            </select>
                          </td>
                        </tr>
                      );
                    })}
                  </tbody>
                </table>
              </div>
            </div>
          )}

          {/* DATA SYNC (.txt) */}
          {activeTab === 'sync' && (
            <div className="grid grid-cols-1 lg:grid-cols-2 gap-6">
              <div className="bg-white border border-zinc-200 rounded-lg p-5 space-y-3">
                <div className="flex items-center justify-between">
                  <div>
                    <h2 className="text-sm font-semibold text-zinc-950">Backend/Data/products.txt</h2>
                    <p className="text-xs text-zinc-500 mt-0.5">
                      Format: <code className="text-[11px] bg-zinc-100 px-1 rounded">id|name|category|price|stock</code>
                    </p>
                  </div>
                </div>
                <textarea
                  value={productsTxtInput}
                  onChange={(e) => setProductsTxtInput(e.target.value)}
                  rows={8}
                  className="w-full p-3 font-mono text-xs bg-zinc-50 border border-zinc-200 rounded-md focus:outline-none focus:ring-1 focus:ring-zinc-950"
                />
                <div className="flex items-center gap-2">
                  <button
                    onClick={handleImportProducts}
                    className="inline-flex items-center gap-1.5 px-3 py-1.5 rounded-md bg-zinc-950 text-white text-xs font-medium hover:bg-zinc-800 cursor-pointer"
                  >
                    <Upload className="w-3.5 h-3.5" />
                    Import into Dashboard
                  </button>
                  <button
                    onClick={() => copyToClipboard(serializeProductsTxt(products), 'products.txt')}
                    className="inline-flex items-center gap-1.5 px-3 py-1.5 rounded-md border border-zinc-200 bg-white text-zinc-700 text-xs font-medium hover:bg-zinc-50 cursor-pointer"
                  >
                    <Download className="w-3.5 h-3.5" />
                    Copy Export
                  </button>
                </div>
              </div>

              <div className="bg-white border border-zinc-200 rounded-lg p-5 space-y-3">
                <div className="flex items-center justify-between">
                  <div>
                    <h2 className="text-sm font-semibold text-zinc-950">Backend/Data/orders.txt</h2>
                    <p className="text-xs text-zinc-500 mt-0.5">
                      Format: <code className="text-[11px] bg-zinc-100 px-1 rounded">orderId|customerId|productId|qty|total|status</code>
                    </p>
                  </div>
                </div>
                <textarea
                  value={ordersTxtInput}
                  onChange={(e) => setOrdersTxtInput(e.target.value)}
                  rows={8}
                  className="w-full p-3 font-mono text-xs bg-zinc-50 border border-zinc-200 rounded-md focus:outline-none focus:ring-1 focus:ring-zinc-950"
                />
                <div className="flex items-center gap-2">
                  <button
                    onClick={handleImportOrders}
                    className="inline-flex items-center gap-1.5 px-3 py-1.5 rounded-md bg-zinc-950 text-white text-xs font-medium hover:bg-zinc-800 cursor-pointer"
                  >
                    <Upload className="w-3.5 h-3.5" />
                    Import into Dashboard
                  </button>
                  <button
                    onClick={() => copyToClipboard(serializeOrdersTxt(orders), 'orders.txt')}
                    className="inline-flex items-center gap-1.5 px-3 py-1.5 rounded-md border border-zinc-200 bg-white text-zinc-700 text-xs font-medium hover:bg-zinc-50 cursor-pointer"
                  >
                    <Download className="w-3.5 h-3.5" />
                    Copy Export
                  </button>
                </div>
              </div>
            </div>
          )}

          {/* ADMIN PROFILE */}
          {activeTab === 'profile' && (
            <div className="max-w-xl bg-white border border-zinc-200 rounded-lg p-6 space-y-5">
              <div className="flex items-center gap-4">
                <div className="w-12 h-12 rounded-full bg-zinc-950 text-white flex items-center justify-center text-sm font-semibold">
                  SM
                </div>
                <div>
                  <h2 className="text-base font-semibold text-zinc-950">Syed Muhammad Salik</h2>
                  <p className="text-xs text-zinc-500">salik@ecommerce.com</p>
                </div>
              </div>

              <div className="border-t border-zinc-200 pt-4 space-y-3 text-xs">
                <div className="flex justify-between">
                  <span className="text-zinc-500">User ID</span>
                  <span className="font-mono text-zinc-900">1</span>
                </div>
                <div className="flex justify-between">
                  <span className="text-zinc-500">OOP Hierarchy</span>
                  <span className="font-mono text-zinc-900">User (Abstract) → Admin</span>
                </div>
                <div className="flex justify-between">
                  <span className="text-zinc-500">Role Title</span>
                  <span className="font-medium text-zinc-900">Administrator</span>
                </div>
                <div className="flex justify-between">
                  <span className="text-zinc-500">Access Scope</span>
                  <span className="text-zinc-900">Full Product & Order Management (FR-04 Enabled)</span>
                </div>
              </div>
            </div>
          )}
        </main>
      </div>

      {/* Add / Edit Slide-over Drawer */}
      {drawerOpen && (
        <div className="fixed inset-0 z-40 flex justify-end bg-black/20">
          <div className="w-full max-w-md bg-white h-full border-l border-zinc-200 flex flex-col">
            <div className="h-14 px-5 border-b border-zinc-200 flex items-center justify-between">
              <h3 className="text-sm font-semibold text-zinc-950">
                {editingId === null ? 'Add Product' : `Edit Product #${editingId}`}
              </h3>
              <button
                onClick={() => setDrawerOpen(false)}
                className="p-1 rounded hover:bg-zinc-100 text-zinc-500 cursor-pointer"
              >
                <X className="w-4 h-4" />
              </button>
            </div>
            <form onSubmit={handleSaveProduct} className="p-5 space-y-4 flex-1 overflow-y-auto">
              {formError && (
                <div className="p-3 rounded-md bg-red-50 border border-red-200 text-xs text-red-700 flex items-start gap-2">
                  <AlertCircle className="w-4 h-4 shrink-0 mt-0.5" />
                  <span>{formError}</span>
                </div>
              )}

              <div>
                <label className="block text-xs font-medium text-zinc-700 mb-1">Product ID</label>
                <input
                  type="number"
                  disabled={editingId !== null}
                  value={formState.id}
                  onChange={(e) => setFormState({ ...formState, id: e.target.value })}
                  className="w-full px-3 py-2 border border-zinc-200 rounded-md text-sm disabled:bg-zinc-50 disabled:text-zinc-500 focus:outline-none focus:ring-1 focus:ring-zinc-950"
                />
              </div>

              <div>
                <label className="block text-xs font-medium text-zinc-700 mb-1">Product Name</label>
                <input
                  type="text"
                  value={formState.name}
                  onChange={(e) => setFormState({ ...formState, name: e.target.value })}
                  className="w-full px-3 py-2 border border-zinc-200 rounded-md text-sm focus:outline-none focus:ring-1 focus:ring-zinc-950"
                />
              </div>

              <div>
                <label className="block text-xs font-medium text-zinc-700 mb-1">Category</label>
                <input
                  type="text"
                  value={formState.category}
                  onChange={(e) => setFormState({ ...formState, category: e.target.value })}
                  className="w-full px-3 py-2 border border-zinc-200 rounded-md text-sm focus:outline-none focus:ring-1 focus:ring-zinc-950"
                />
              </div>

              <div className="grid grid-cols-2 gap-3">
                <div>
                  <label className="block text-xs font-medium text-zinc-700 mb-1">Price (PKR)</label>
                  <input
                    type="number"
                    min="0"
                    step="any"
                    value={formState.price}
                    onChange={(e) => setFormState({ ...formState, price: e.target.value })}
                    className="w-full px-3 py-2 border border-zinc-200 rounded-md text-sm tabular-nums focus:outline-none focus:ring-1 focus:ring-zinc-950"
                  />
                </div>
                <div>
                  <label className="block text-xs font-medium text-zinc-700 mb-1">Stock</label>
                  <input
                    type="number"
                    min="0"
                    value={formState.stock}
                    onChange={(e) => setFormState({ ...formState, stock: e.target.value })}
                    className="w-full px-3 py-2 border border-zinc-200 rounded-md text-sm tabular-nums focus:outline-none focus:ring-1 focus:ring-zinc-950"
                  />
                </div>
              </div>

              <div className="pt-4 flex items-center justify-end gap-2">
                <button
                  type="button"
                  onClick={() => setDrawerOpen(false)}
                  className="px-3 py-2 rounded-md border border-zinc-200 text-xs font-medium text-zinc-700 hover:bg-zinc-50 cursor-pointer"
                >
                  Cancel
                </button>
                <button
                  type="submit"
                  className="px-4 py-2 rounded-md bg-zinc-950 text-white text-xs font-medium hover:bg-zinc-800 cursor-pointer"
                >
                  {editingId === null ? 'Save Product' : 'Update Product'}
                </button>
              </div>
            </form>
          </div>
        </div>
      )}

      {/* Toast Notification */}
      {toast && (
        <div
          className={`fixed bottom-5 right-5 z-50 flex items-center gap-2 px-4 py-2.5 rounded-lg border text-xs font-medium shadow-sm ${
            toast.type === 'error'
              ? 'bg-red-50 border-red-200 text-red-800'
              : 'bg-zinc-950 border-zinc-800 text-white'
          }`}
        >
          {toast.type === 'error' ? (
            <AlertCircle className="w-4 h-4 shrink-0" />
          ) : (
            <CheckCircle2 className="w-4 h-4 shrink-0" />
          )}
          <span>{toast.message}</span>
        </div>
      )}
    </div>
  );
}