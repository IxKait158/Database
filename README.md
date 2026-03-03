# Student Project Management System (MVC + PostgreSQL)

A C++ console application that implements a comprehensive student project management system. The program is built using the **MVC (Model-View-Controller)** architectural pattern and natively interacts with a **PostgreSQL** database using the `libpq` C API.

## Core Features

The application supports full database management operations for key entities: Students, Projects, Instructors, and Project Participation.

* **Read:** Fetch and seamlessly display formatted table contents directly in the console.
* **Create:** Insert new records with strict foreign key validation to maintain relational integrity.
* **Update:** Modify existing database records based on their unique primary keys (IDs).
* **Delete:** Safely remove records with built-in checks for relational data constraints to prevent orphaned data.
* **Bulk Data Generation:** Automated creation of mock data for stress testing. It leverages the PostgreSQL `generate_series` SQL function to rapidly insert thousands of records in a highly optimized manner.
* **Advanced Search & Benchmarking:** Executes specific, complex search queries while measuring and logging their execution time for performance analysis:
  * Search for projects using a partial match of the instructor's name (pattern matching).
  * Filter students who started their participation in a project after a specified date.
  * Retrieve detailed, joined information using a specific Participation ID.

## Tech Stack & Architecture

* **Language:** C++
* **Architecture:** Model-View-Controller (MVC) Pattern
* **Database:** PostgreSQL
* **Database Driver:** `libpq` (Official PostgreSQL C library)