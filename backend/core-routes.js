
import express from "express";
import { runCore } from "./core.js";
import { verifyToken } from "./auth/auth.js";

const router = express.Router();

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
  } catch {
    return res.status(401).json({
      status: "error",
      message: "Invalid or expired token"
    });
  }
}

router.post("/page-replacement", authenticate, async (req, res) => {
  try {
    const { algorithm, frames, pages } = req.body;

    const allowedAlgorithms = ["FIFO", "LRU", "OPTIMAL", "CLOCK"];

    if (
      !allowedAlgorithms.includes(algorithm) ||
      !Number.isInteger(frames) ||
      frames < 1 ||
      !Array.isArray(pages) ||
      pages.length < 1 ||
      pages.length > 1000 ||
      !pages.every(page => Number.isInteger(page) && page >= 0)
    ) {
      return res.status(400).json({
        status: "error",
        message: "Invalid algorithm, frames or pages"
      });
    }

    const input = `${algorithm} ${frames} ${pages.length}\n${pages.join(" ")}\n`;

    const result = await runCore(input);

    return res.status(200).json({
      status: "success",
      result
    });

  } catch (error) {
    const timeout = error.message.includes("timed out");

    return res.status(timeout ? 504 : 500).json({
      status: "error",
      message: timeout
        ? "C++ core execution timed out"
        : "Simulation failed"
    });
  }
});

export default router;
