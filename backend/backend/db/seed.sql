-- MemLab demo seed data

INSERT INTO users (name, email, password_hash)
VALUES (
    'Demo User',
    'demo@memlab.com',
    'demo_hash'
)
ON CONFLICT (email) DO NOTHING;

INSERT INTO scenarios (user_id, name, algorithm, input_data)
SELECT
    id,
    'Sample Paging Scenario',
    'FIFO',
    '{"pages": [1, 2, 3, 1, 4], "frames": 3}'::jsonb
FROM users
WHERE email = 'demo@memlab.com'
AND NOT EXISTS (
    SELECT 1
    FROM scenarios
    WHERE user_id = users.id
    AND name = 'Sample Paging Scenario'
);
