-- MemLab migration tracking table

CREATE TABLE IF NOT EXISTS schema_migrations (
    id SERIAL PRIMARY KEY,
    migration_name VARCHAR(255) UNIQUE NOT NULL,
    applied_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- Record the initial database migration
INSERT INTO schema_migrations (migration_name)
VALUES ('001_initial_schema.sql')
ON CONFLICT (migration_name) DO NOTHING;
