import "dotenv/config";
import pg from "pg";

const { Pool } = pg;

const pool = new Pool({
  connectionString: process.env.DATABASE_URL
});

// Check database connection
pool.on("connect", () => {
  console.log("PostgreSQL database connected!");
});

pool.on("error", (error) => {
  console.error("Database error:", error.message);
});

export default pool;
