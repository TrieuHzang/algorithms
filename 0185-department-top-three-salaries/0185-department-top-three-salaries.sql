# Write your MySQL query statement below
WITH RankedEmployee AS (
    SELECT
        departmentId,
        name,
        salary,
        DENSE_RANK() OVER (
            PARTITION BY departmentId
            ORDER BY salary DESC
        ) AS salary_rank
    FROM Employee
)

SELECT
    d.name AS Department,
    e.name AS Employee,
    e.salary AS Salary
FROM RankedEmployee e
JOIN Department d
    ON e.departmentId = d.id
WHERE e.salary_rank <= 3;