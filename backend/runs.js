import express from "express";
import pool from "./database.js";
import { verifyToken } from "./auth/auth.js";

const router = express.Router();

// Authentication middleware
function authenticate(req, res, next) {
  try {
    const header = req.headers.authorization;

    if (!header || !header.startsWith("Bearer ")) {
      return res.status(401).json({
        status: "error",
        message: "Authentication token required"
      });
    }

    req.user = verifyToken(header.split(" ")[1]);
    next();
  } catch (error) {
    return res.status(401).json({
      status: "error",
      message: "Invalid or expired token"
    });
  }
}

// Get saved runs
router.get("/", authenticate, async (req, res) => {
  try {
    const result = await pool.query(
      `SELECT runs.*
       FROM runs
       JOIN scenarios ON runs.scenario_id = scenarios.id
       WHERE scenarios.user_id = $1
       ORDER BY runs.id DESC`,
      [req.user.id]
    );

    res.status(200).json({
      status: "success",
      runs: result.rows
    });
  } catch (error) {
    res.status(500).json({
      status: "error",
      message: "Could not fetch runs"
    });
  }
});

// Save a simulation result
router.post("/", authenticate, async (req, res) => {
  try {
    const { scenario_id, result: runResult } = req.body;

    if (!scenario_id || runResult === undefined) {
      return res.status(400).json({
        status: "error",
        message: "scenario_id and result are required"
      });
    }

    const scenario = await pool.query(
      "SELECT id FROM scenarios WHERE id = $1 AND user_id = $2",
      [scenario_id, req.user.id]
    );

    if (scenario.rows.length === 0) {
      return res.status(404).json({
        status: "error",
        message: "Scenario not found"
      });
    }

    const savedRun = await pool.query(
      `INSERT INTO runs (scenario_id, result)
       VALUES ($1, $2)
       RETURNING *`,
      [scenario_id, runResult]
    );

    res.status(201).json({
      status: "success",
      run: savedRun.rows[0]
    });
  } catch (error) {
    res.status(500).json({
      status: "error",
      message: "Could not save run"
    });
  }
});

export default router;
