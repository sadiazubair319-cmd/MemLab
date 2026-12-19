import express from "express";

const app = express();
const PORT = 3000;

// Middleware to read JSON data
app.use(express.json());

// Health check API
app.get("/api/health", (req, res) => {
  res.status(200).json({
    status: "success",
    message: "MemLab backend is running!"
  });
});

// Start server
app.listen(PORT, () => {
  console.log(`MemLab server running on port ${PORT}`);
});
