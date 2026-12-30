CREATE DATABASE IF NOT EXISTS food_delivery;
USE food_delivery;

CREATE TABLE locations (
    id   INT PRIMARY KEY,
    name VARCHAR(100) NOT NULL
);

CREATE TABLE roads (
    from_id     INT NOT NULL,
    to_id       INT NOT NULL,
    distance_km DECIMAL(6,2) NOT NULL CHECK (distance_km > 0),
    PRIMARY KEY (from_id, to_id),
    FOREIGN KEY (from_id) REFERENCES locations(id),
    FOREIGN KEY (to_id) REFERENCES locations(id)
);

CREATE TABLE restaurants (
    id          INT PRIMARY KEY,
    name        VARCHAR(100) NOT NULL,
    location_id INT NOT NULL,
    FOREIGN KEY (location_id) REFERENCES locations(id)
);

CREATE TABLE orders (
    id                   INT AUTO_INCREMENT PRIMARY KEY,
    restaurant_id        INT NOT NULL,
    customer_location_id INT NOT NULL,
    distance_km          DECIMAL(8,2) NOT NULL,
    created_at           TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (restaurant_id) REFERENCES restaurants(id),
    FOREIGN KEY (customer_location_id) REFERENCES locations(id)
);
