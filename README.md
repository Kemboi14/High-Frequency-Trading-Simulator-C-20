# High-Frequency Trading Simulator – C++20

A high-performance HFT trading simulator built with modern C++20, featuring a real-time web dashboard for monitoring and interaction.

## 🚀 Features

### Core Simulator
- **Modern C++20**: Utilizes latest C++ features with strict performance optimizations
- **Lock-free Ring Buffer**: High-performance concurrent data structures for low-latency processing
- **Nanosecond Precision**: Timestamp accuracy for realistic HFT simulation
- **Order Book Engine**: Complete limit order book with price-time priority matching
- **Market Data Handler**: CSV-based feed handler supporting Add/Cancel/Modify/Trade events
- **Strategy Framework**: Extensible strategy system with MarketMaker implementation
- **Latency Analytics**: Real-time latency tracking with percentile statistics (p50, p95, p99)

### Web Dashboard
- **React Frontend**: Modern, responsive dashboard with real-time updates
- **Interactive Trading**: Place orders through web interface
- **Live Visualization**: Order book depth, latency charts, and trade analytics
- **REST API Bridge**: Express server connecting frontend to C++ simulator
- **Real-time Results**: Instant feedback on order execution and market impact

## 🏗️ Architecture

```
├── src/
│   ├── engine/          # OrderBook, MatchingEngine, Order, Trade
│   ├── marketdata/      # FeedHandler, MarketEvent processing
│   ├── simulator/       # Exchange orchestrator, Clock
│   ├── strategy/        # Strategy framework, MarketMaker
│   ├── concurrency/     # Lock-free RingBuffer
│   ├── latency/         # LatencyTracker with statistics
│   └── common/          # Types and utilities
├── dashboard/
│   ├── src/            # React frontend
│   ├── server.js       # Express API bridge
│   └── public/         # Static assets
└── tests/              # Unit tests
```

## 🛠️ Build & Run

### Prerequisites
- C++20 compatible compiler (GCC 10+, Clang 12+)
- CMake 3.20+
- Node.js 16+ (for dashboard)
- npm or yarn

### Build the Simulator
```bash
mkdir build && cd build
cmake ..
make
```

### Run the Simulator
```bash
# Run with default data
./build/hft_sim

# Run with custom files
./build/hft_sim market_data.csv results.json
```

### Start the Dashboard
```bash
cd dashboard
npm install
npm run dev
```

### Start the API Bridge
```bash
cd dashboard
node server.js
```

## 📊 Usage

1. **Build the project** using the commands above
2. **Start the API bridge** (`node server.js`) - runs on port 3001
3. **Launch the dashboard** (`npm run dev`) - runs on port 5173
4. **Open browser** to `http://localhost:5173` to access the trading dashboard
5. **Place orders** through the web interface and see real-time simulation results

## 🧪 Testing
```bash
# Run unit tests
cd build
make test

# Or run specific test
./build/test_orderbook
```

## 📈 Performance

- **Latency**: Sub-microsecond order processing
- **Throughput**: Millions of events per second capability
- **Memory**: Efficient lock-free data structures
- **Accuracy**: Nanosecond timestamp precision

## 🔧 Configuration

- Market data files use CSV format: `timestamp,type,order_id,price,quantity,side`
- Types: 0=Add, 1=Cancel, 2=Modify, 3=Trade
- Sides: 0=Buy, 1=Sell
- Price: Fixed-point with 4 decimal places (price * 10^4)

## 🎯 Features in Detail

### Order Matching Engine
- Price-time priority matching
- Immediate-or-cancel (IOC) support
- Fill-or-kill (FOK) capability
- Partial order execution

### Strategy System
- Abstract strategy interface
- Market maker implementation
- Event-driven callbacks
- Extensible for custom strategies

### Analytics & Monitoring
- Real-time latency metrics
- Order book depth visualization
- Trade execution statistics
- Market impact analysis

## 🤝 Contributing

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Add tests for new functionality
5. Submit a pull request

## 📄 License

This project is open source and available under the [MIT License](LICENSE).

## 🔗 Related Projects

- [High-Frequency Trading Systems](https://github.com/topics/high-frequency-trading)
- [C++ Trading Systems](https://github.com/topics/cpp-trading)
- [Financial Simulators](https://github.com/topics/financial-simulation)

---

Built with ❤️ using C++20, React, and modern web technologies.
