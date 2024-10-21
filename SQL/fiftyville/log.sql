-- Keep a log of any SQL queries you execute as you solve the mystery.

SELECT crime_scene_reports.description
FROM crime_scene_reports
WHERE year = 2023 AND month = 7 AND day = 28
AND street = "Humphrey Street";

SELECT interviews.name, interviews.transcript
FROM interviews
WHERE year = 2023 AND month = 7 AND day = 28
AND interviews.transcript LIKE '%bakery%';

SELECT people.name, atm_transactions.amount
FROM people
JOIN bank_accounts
ON people.id = bank_accounts.person_id
JOIN atm_transactions
ON bank_accounts.account_number = atm_transactions.account_number
WHERE atm_transactions.year = 2023 AND atm_transactions.month = 7 AND atm_transactions.day = 28
AND atm_transactions.atm_location = 'Leggett Street'
AND atm_transactions.transaction_type = 'withdraw';

SELECT people.name, bakery_security_logs.hour, bakery_security_logs.minute
FROM people
JOIN bakery_security_logs
ON people.license_plate = bakery_security_logs.license_plate
WHERE bakery_security_logs.year = 2023 AND bakery_security_logs.month = 7 AND bakery_security_logs.day = 28
AND bakery_security_logs.hour = 10
AND bakery_security_logs.minute >= 15 AND bakery_security_logs.minute <= 25
AND bakery_security_logs.activity = 'exit'
ORDER BY bakery_security_logs.minute;

SELECT airports.abbreviation, airports.full_name
FROM airports
WHERE city = 'Fiftyville';

SELECT flights.id, airports.full_name, airports.city, flights.hour, flights.minute
FROM airports
JOIN flights
ON airports.id = flights.destination_airport_id
WHERE flights.origin_airport_id =
(
    SELECT id
    FROM airports
    WHERE city = 'Fiftyville'
)
AND flights.year = 2023 AND flights.month = 7 AND flights.day = 29
ORDER BY flights.hour;

SELECT passengers.flight_id, people.name, passengers.passport_number, passengers.seat
FROM people
JOIN passengers
ON people.passport_number = passengers.passport_number
JOIN flights
ON passengers.flight_id = flights.id
WHERE flights.year = 2023 AND flights.month = 7 AND flights.day = 29
AND flights.hour = 8 AND flights.minute = 20
ORDER BY passengers.passport_number;

SELECT people.name, phone_calls.duration
FROM people
JOIN phone_calls ON people.phone_number = phone_calls.caller
WHERE phone_calls.year = 2023 AND phone_calls.month = 7 AND phone_calls.day = 28
AND phone_calls.duration <= 60
ORDER BY phone_calls.duration;

SELECT people.name, phone_calls.duration
FROM people
JOIN phone_calls
ON people.phone_number = phone_calls.receiver
WHERE phone_calls.year = 2023 AND phone_calls.month = 7 AND phone_calls.day = 28
AND phone_calls.duration <= 60
ORDER BY phone_calls.duration;
