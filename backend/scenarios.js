import express from "express";
import pool from "./database.js";
import { verifyToken } from "./auth/auth.js";

const router = express.Router();

// Verify user authentication
function authenticate(req, res, next) {
  try {
    const header = req.headers.authorization;

    if (!header || !header.startsWith("Bearer ")) {
      return res.status(401).json({
        status: "error",
        message: "Authentication token required"
      });
    }

    const token = header.split(" ")[1];
    req.user = verifyToken(token);
    next();

  } catch (error) {
    return res.status(401).json({
      status: "error",
      message: "Invalid or expired token"
    });
  }
}

// Get user's scenarios
router.get("/", authenticate, async (req, res) => {
  try {
    const result = await pool.query(
      "SELECT * FROM scenarios WHERE user_id = $1 ORDER BY id DESC",
      [req.user.id]
    );

    res.status(200).json({
      status: "success",
      scenarios: result.rows
    });

  } catch (error) {
    res.status(500).json({
      status: "error",
      message: "Could not fetch scenarios"
    });
  }
});

// Create a new scenario
router.post("/", authenticate, async (req, res) => {
  try {
    const { name, algorithm, input_data } = req.body;

    if (!name || !algorithm || !input_data) {
      return res.status(400).json({
        status: "error",
        message: "Name, algorithm and input_data are required"
      });
    }

    const result = await pool.query(
      `INSERT INTO scenarios
       (user_id, name, algorithm, input_data)
       VALUES ($1, $2, $3, $4)
       RETURNING *`,
      [req.user.id, name, algorithm, input_data]
    );

    res.status(201).json({
      status: "success",
      scenario: result.rows[0]
    });

  } catch (error) {
    res.status(500).json({
      status: "error",
      message: "Could not create scenario"
    });
  }
});

export default router;
