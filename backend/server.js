import express from "express";
import pool from "./database.js";
import authRoutes from "./auth/routes.js";
import scenarioRoutes from "./scenarios.js";
import runRoutes from "./runs.js";
import coreRoutes from "./core-routes.js";

const app = express();
app.use((req, res, next) => {
  res.setTimeout(10000, () => {
    res.status(504).json({
      status: "error",
      message: "Request timeout"
    });
  });

  next();
});
const PORT = process.env.PORT || 3000;

app.use(express.json());
app.use("/api/auth", authRoutes);
app.use("/api/scenarios", scenarioRoutes);
app.use("/api/runs", runRoutes);
app.use("/api/core", coreRoutes);

// Health check API
app.get("/api/health", (req, res) => {
  res.status(200).json({
    status: "success",
    message: "MemLab backend is running!"
  });
});

// Test database connection
app.get("/api/db-test", async (req, res) => {
  try {
    const result = await pool.query("SELECT NOW()");

    res.status(200).json({
      status: "success",
      message: "Database connected successfully!",
      time: result.rows[0].now
    });
  } catch (error) {
    res.status(500).json({
      status: "error",
      message: "Database connection failed"
    });
  }
});

app.listen(PORT, () => {
  console.log(`MemLab server running on port ${PORT}`);
});
