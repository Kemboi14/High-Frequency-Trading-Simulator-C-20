import React, { useState, useEffect } from 'react';
import {
    BarChart, Bar, XAxis, YAxis, CartesianGrid, Tooltip, ResponsiveContainer,
    Cell, Legend, AreaChart, Area
} from 'recharts';
import { Activity, BarChart3, Clock, Zap, ArrowUpRight, ArrowDownLeft, Plus, Trash2, Send } from 'lucide-react';

const API_URL = 'http://localhost:3001/api';

function App() {
    const [data, setData] = useState(null);
    const [loading, setLoading] = useState(true);
    const [order, setOrder] = useState({ side: 'buy', price: 10000, quantity: 10 });
    const [placing, setPlacing] = useState(false);

    const fetchData = async () => {
        try {
            const res = await fetch(`${API_URL}/results`);
            if (res.ok) {
                const json = await res.json();
                setData(json);
            }
        } catch (err) {
            console.error("Error loading results:", err);
        } finally {
            setLoading(false);
        }
    };

    useEffect(() => {
        fetchData();
    }, []);

    const handlePlaceOrder = async (e) => {
        e.preventDefault();
        setPlacing(true);
        try {
            const res = await fetch(`${API_URL}/order`, {
                method: 'POST',
                headers: { 'Content-Type': 'application/json' },
                body: JSON.stringify(order)
            });
            const result = await res.json();
            setData(result.results);
        } catch (err) {
            alert("Failed to place order: " + err.message);
        } finally {
            setPlacing(false);
        }
    };

    const handleReset = async () => {
        if (!confirm("Are you sure you want to reset the simulation?")) return;
        await fetch(`${API_URL}/reset`, { method: 'POST' });
        setData(null);
        fetchData();
    };

    if (loading) return (
        <div className="dashboard-container" style={{ display: 'flex', justifyContent: 'center', alignItems: 'center', height: '100vh' }}>
            <h1>Initializing HFT Engine...</h1>
        </div>
    );

    const { latency, order_book, trades } = data || { latency: { mean: 0, p99: 0, count: 0 }, order_book: { bids: [], asks: [] }, trades: [] };

    // Prepare depth data
    const bids = [...order_book.bids].sort((a, b) => b.price - a.price);
    const asks = [...order_book.asks].sort((a, b) => a.price - b.price);

    return (
        <div className="dashboard-container">
            <header style={{ marginBottom: '2rem', display: 'flex', justifyContent: 'space-between', alignItems: 'center' }}>
                <div>
                    <h1 style={{ margin: 0, fontSize: '2.5rem', background: 'linear-gradient(90deg, #3fb950, #2ea043)', WebkitBackgroundClip: 'text', WebkitTextFillColor: 'transparent' }}>
                        HFT Simulator
                    </h1>
                    <p style={{ color: '#8b949e', marginTop: '0.2rem' }}>Real-time Matching Engine & Latency Analysis</p>
                </div>
                <div style={{ display: 'flex', gap: '1rem' }}>
                    <button onClick={handleReset} className="card" style={{ padding: '0.75rem 1rem', display: 'flex', gap: '0.5rem', alignItems: 'center', cursor: 'pointer', background: 'transparent', color: '#f85149' }}>
                        <Trash2 size={18} /> Reset
                    </button>
                    <div className="card" style={{ padding: '0.75rem 1.5rem', display: 'flex', gap: '1rem', alignItems: 'center' }}>
                        <Activity size={20} color="#3fb950" />
                        <span style={{ fontWeight: 600 }}>Engine Active</span>
                    </div>
                </div>
            </header>

            <div style={{ display: 'grid', gridTemplateColumns: '1fr 350px', gap: '1.5rem', marginBottom: '1.5rem' }}>
                {/* Left Side: Stats and Charts */}
                <div>
                    <div className="stats-grid">
                        <div className="card">
                            <div className="stat-label">Mean Latency</div>
                            <div className="stat-value">{latency.mean.toFixed(2)} ns</div>
                            <div style={{ display: 'flex', alignItems: 'center', gap: '0.5rem', color: '#8b949e', fontSize: '0.8rem', marginTop: '0.5rem' }}>
                                <Clock size={14} /> Low-latency processing
                            </div>
                        </div>
                        <div className="card">
                            <div className="stat-label">P99 Latency</div>
                            <div className="stat-value" style={{ color: '#d29922' }}>{latency.p99} ns</div>
                            <div style={{ display: 'flex', alignItems: 'center', gap: '0.5rem', color: '#8b949e', fontSize: '0.8rem', marginTop: '0.5rem' }}>
                                <Zap size={14} /> Tail latency tracked
                            </div>
                        </div>
                    </div>

                    <div className="card" style={{ marginBottom: '1.5rem' }}>
                        <h3 style={{ marginBottom: '1.5rem', display: 'flex', alignItems: 'center', gap: '0.5rem' }}>
                            <BarChart3 size={20} /> Order Book Depth
                        </h3>
                        <div style={{ height: '350px' }}>
                            <ResponsiveContainer width="100%" height="100%">
                                <BarChart data={[...bids.reverse(), ...asks]} margin={{ top: 10, right: 30, left: 0, bottom: 0 }}>
                                    <CartesianGrid strokeDasharray="3 3" stroke="#30363d" vertical={false} />
                                    <XAxis dataKey="price" stroke="#8b949e" fontSize={12} />
                                    <YAxis stroke="#8b949e" fontSize={12} />
                                    <Tooltip
                                        contentStyle={{ backgroundColor: '#161b22', border: '1px solid #30363d', borderRadius: '8px' }}
                                        itemStyle={{ color: '#c9d1d9' }}
                                    />
                                    <Bar dataKey="quantity">
                                        {[...bids, ...asks].map((entry, index) => (
                                            <Cell key={`cell-${index}`} fill={index < bids.length ? '#238636' : '#da3633'} />
                                        ))}
                                    </Bar>
                                </BarChart>
                            </ResponsiveContainer>
                        </div>
                    </div>
                </div>

                {/* Right Side: Order Entry */}
                <div className="card">
                    <h3 style={{ marginBottom: '1.5rem', display: 'flex', alignItems: 'center', gap: '0.5rem' }}>
                        <Plus size={20} /> New Order
                    </h3>
                    <form onSubmit={handlePlaceOrder}>
                        <div style={{ marginBottom: '1rem' }}>
                            <label style={{ display: 'block', color: '#8b949e', marginBottom: '0.5rem', fontSize: '0.875rem' }}>Side</label>
                            <div style={{ display: 'flex', gap: '0.5rem' }}>
                                <button type="button" onClick={() => setOrder({ ...order, side: 'buy' })} style={{ flex: 1, padding: '0.75rem', borderRadius: '6px', border: '1px solid #30363d', background: order.side === 'buy' ? '#238636' : 'transparent', color: 'white', cursor: 'pointer' }}>BUY</button>
                                <button type="button" onClick={() => setOrder({ ...order, side: 'sell' })} style={{ flex: 1, padding: '0.75rem', borderRadius: '6px', border: '1px solid #30363d', background: order.side === 'sell' ? '#da3633' : 'transparent', color: 'white', cursor: 'pointer' }}>SELL</button>
                            </div>
                        </div>
                        <div style={{ marginBottom: '1rem' }}>
                            <label style={{ display: 'block', color: '#8b949e', marginBottom: '0.5rem', fontSize: '0.875rem' }}>Price</label>
                            <input type="number" step="1" value={order.price} onChange={e => setOrder({ ...order, price: parseInt(e.target.value) })} style={{ width: '100%', padding: '0.75rem', borderRadius: '6px', border: '1px solid #30363d', background: '#0d1117', color: 'white', boxSizing: 'border-box' }} />
                        </div>
                        <div style={{ marginBottom: '1.5rem' }}>
                            <label style={{ display: 'block', color: '#8b949e', marginBottom: '0.5rem', fontSize: '0.875rem' }}>Quantity</label>
                            <input type="number" value={order.quantity} onChange={e => setOrder({ ...order, quantity: parseInt(e.target.value) })} style={{ width: '100%', padding: '0.75rem', borderRadius: '6px', border: '1px solid #30363d', background: '#0d1117', color: 'white', boxSizing: 'border-box' }} />
                        </div>
                        <button type="submit" disabled={placing} style={{ width: '100%', padding: '1rem', borderRadius: '6px', border: 'none', background: '#1f6feb', color: 'white', fontWeight: 600, cursor: 'pointer', display: 'flex', alignItems: 'center', justifyContent: 'center', gap: '0.5rem' }}>
                            {placing ? 'Processing...' : <><Send size={18} /> Place Order</>}
                        </button>
                    </form>

                    <div style={{ marginTop: '2rem' }}>
                        <h4 style={{ color: '#8b949e', fontSize: '0.75rem', textTransform: 'uppercase', letterSpacing: '0.05em', marginBottom: '1rem' }}>Recent Trades</h4>
                        <div style={{ maxHeight: '200px', overflowY: 'auto' }}>
                            {trades.length === 0 ? (
                                <p style={{ color: '#484f58', fontSize: '0.875rem' }}>No trades yet</p>
                            ) : (
                                trades.map((t, i) => (
                                    <div key={i} style={{ display: 'flex', justifyContent: 'space-between', padding: '0.5rem 0', borderBottom: '1px solid #21262d', fontSize: '0.875rem' }}>
                                        <span style={{ color: t.side === 0 ? '#3fb950' : '#f85149' }}>{t.side === 0 ? 'BUY' : 'SELL'}</span>
                                        <span style={{ fontWeight: 600 }}>{t.price}</span>
                                        <span style={{ color: '#8b949e' }}>qty: {t.quantity}</span>
                                    </div>
                                )).reverse()
                            )}
                        </div>
                    </div>
                </div>
            </div>

            <footer style={{ marginTop: '2rem', padding: '1rem 0', color: '#8b949e', textAlign: 'center', fontSize: '0.8rem' }}>
                High-Frequency Trading Simulator • C++20 Core • React Interface
            </footer>
        </div>
    );
}

export default App;
