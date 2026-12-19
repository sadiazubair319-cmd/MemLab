
# MemLab API Documentation

## Base URL
http://localhost:3000

## 1. Health Check
**GET** `/api/health`

Checks whether the backend server is running.

Success Response: `200 OK`

## 2. Database Connection Test
**GET** `/api/db-test`

Checks the PostgreSQL database connection.

Success Response: `200 OK`

## 3. User Registration
**POST** `/api/auth/register`

Creates a new user account.

Request Body:
```json
{
  "name": "Demo User",
  "email": "demo@example.com",
  "password": "password123"
}
```

Responses:
- `201 Created` – Registration successful.
- `400 Bad Request` – Missing fields or invalid password.
- `409 Conflict` – Email already registered.
- `500 Internal Server Error` – Registration failed.

## 4. User Login
**POST** `/api/auth/login`

Authenticates an existing user.

Request Body:
```json
{
  "email": "demo@example.com",
  "password": "password123"
}
```

Responses:
- `200 OK` – Login successful.
- `400 Bad Request` – Missing fields.
- `401 Unauthorized` – Invalid credentials.
- `500 Internal Server Error` – Login failed.

## 5. Get Scenarios
**GET** `/api/scenarios`

Returns scenarios belonging to the authenticated user.

Header:
`Authorization: Bearer <token>`

Responses:
- `200 OK` – Scenarios retrieved.
- `401 Unauthorized` – Missing or invalid token.
- `500 Internal Server Error` – Request failed.

## 6. Create Scenario
**POST** `/api/scenarios`

Creates a new memory simulation scenario.

Header:
`Authorization: Bearer <token>`

Request Body:
```json
{
  "name": "Paging Demo",
  "algorithm": "FIFO",
  "input_data": {
    "pages": [1, 2, 3, 1, 4],
    "frames": 3
  }
}
```

Responses:
- `201 Created` – Scenario created.
- `400 Bad Request` – Required fields missing.
- `401 Unauthorized` – Authentication required.
- `500 Internal Server Error` – Request failed.

## 7. Get Saved Runs
**GET** `/api/runs`

Returns saved simulation runs for the authenticated user.

Header:
`Authorization: Bearer <token>`

Responses:
- `200 OK` – Runs retrieved.
- `401 Unauthorized` – Authentication required.
- `500 Internal Server Error` – Request failed.

## 8. Save Simulation Run
**POST** `/api/runs`

Saves a simulation result.

Header:
`Authorization: Bearer <token>`

Request Body:
```json
{
  "scenario_id": 1,
  "result": {
    "page_faults": 4,
    "page_hits": 1
  }
}
```

Responses:
- `201 Created` – Run saved.
- `400 Bad Request` – Required fields missing.
- `401 Unauthorized` – Authentication required.
- `404 Not Found` – Scenario not found.
- `500 Internal Server Error` – Request failed.
