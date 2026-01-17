import express from 'express';
import cors from 'cors';
import bodyParser from 'body-parser';
import { exec } from 'child_process';
import fs from 'fs';
import path from 'path';
import { fileURLToPath } from 'url';

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);

const app = express();
const port = 3001;

app.use(cors());
app.use(bodyParser.json());

const PROJECT_ROOT = path.join(__dirname, '..');
const BIN_PATH = path.join(PROJECT_ROOT, 'build', 'hft_sim');
const LIVE_DATA_PATH = path.join(PROJECT_ROOT, 'market_data_live.csv');
const RESULTS_PATH = path.join(PROJECT_ROOT, 'simulation_results.json');
const DASHBOARD_RESULTS_PATH = path.join(__dirname, 'public', 'results.json');

// Initialize live data with headers if not exists
if (!fs.existsSync(LIVE_DATA_PATH)) {
    fs.writeFileSync(LIVE_DATA_PATH, "# timestamp,type,order_id,price,quantity,side\n");
}

app.post('/api/order', (req, res) => {
    const { side, price, quantity } = req.body;
    const timestamp = Date.now();
    const orderId = Math.floor(Math.random() * 10000);

    // Add to CSV: timestamp, type(0=Add), orderId, price, quantity, side(0=Buy, 1=Sell)
    const newLine = `${timestamp},0,${orderId},${price},${quantity},${side === 'buy' ? 0 : 1}\n`;

    fs.appendFileSync(LIVE_DATA_PATH, newLine);

    // Run simulator
    exec(`"${BIN_PATH}" "${LIVE_DATA_PATH}" "${RESULTS_PATH}"`, (error, stdout, stderr) => {
        if (error) {
            console.error(`exec error: ${error}`);
            return res.status(500).json({ error: 'Simulator failed' });
        }

        // Copy results to dashboard public folder
        fs.copyFileSync(RESULTS_PATH, DASHBOARD_RESULTS_PATH);

        const results = JSON.parse(fs.readFileSync(RESULTS_PATH, 'utf8'));
        res.json({ message: 'Order placed', orderId, results });
    });
});

app.get('/api/results', (req, res) => {
    if (fs.existsSync(RESULTS_PATH)) {
        const results = JSON.parse(fs.readFileSync(RESULTS_PATH, 'utf8'));
        res.json(results);
    } else {
        res.status(404).json({ error: 'No results found' });
    }
});

app.post('/api/reset', (req, res) => {
    fs.writeFileSync(LIVE_DATA_PATH, "# timestamp,type,order_id,price,quantity,side\n");
    res.json({ message: 'Reset successful' });
});

app.listen(port, () => {
    console.log(`Bridge API listening at http://localhost:${port}`);
});
