import test from "node:test";
import assert from "node:assert/strict";
import { runCore } from "./core.js";

test("FIFO page replacement returns correct results", async () => {
  const input = "FIFO 3 5\n1 2 3 1 4\n";

  const result = await runCore(input);

  assert.equal(result.algorithm, "FIFO");
  assert.equal(result.page_faults, 4);
  assert.equal(result.page_hits, 1);
});
