import { spawn } from "child_process";
import path from "path";
import { fileURLToPath } from "url";

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);

const corePath = path.resolve(__dirname, "../memlab-core");

export function runCore(input) {
  return new Promise((resolve, reject) => {
    const process = spawn(corePath);

    let output = "";
    let errorOutput = "";

    const timeout = setTimeout(() => {
      process.kill("SIGKILL");
      reject(new Error("C++ core execution timed out"));
    }, 10000);

    process.stdout.on("data", (data) => {
      output += data.toString();
    });

    process.stderr.on("data", (data) => {
      errorOutput += data.toString();
    });

    process.on("error", (error) => {
      clearTimeout(timeout);
      reject(error);
    });

    process.on("close", (code) => {
      clearTimeout(timeout);

      if (code !== 0) {
        reject(new Error(errorOutput || "C++ core failed"));
        return;
      }

      try {
        resolve(JSON.parse(output));
      } catch {
        reject(new Error("Invalid JSON returned by C++ core"));
      }
    });

    process.stdin.end(input);
  });
}
