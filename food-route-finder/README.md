# Food Delivery Route Finder

A C++ REST API that finds the shortest delivery route with Dijkstra's algorithm,
using MySQL for data. Map data is made up.

## Run on Ubuntu (or WSL on Windows)

1. Install tools

       sudo apt update
       sudo apt install g++ cmake pkg-config mysql-server libmysqlclient-dev
       sudo service mysql start

2. Create the database (run these once)

       sudo mysql < sql/schema.sql
       sudo mysql < sql/seed.sql
       sudo mysql -e "CREATE USER 'foodapp'@'localhost' IDENTIFIED BY 'change_me';
                      GRANT SELECT, INSERT ON food_delivery.* TO 'foodapp'@'localhost';"

   Use your own password instead of `change_me`.

3. Settings

       cp .env.example .env     # then edit the password
       set -a; source .env; set +a

4. Build, test, run

       cmake -S . -B build
       cmake --build build
       ctest --test-dir build --output-on-failure
       ./build/server

## Try it (in a second terminal)

    curl http://127.0.0.1:8080/restaurants
    curl http://127.0.0.1:8080/locations
    curl "http://127.0.0.1:8080/route?from=20&to=6"
    curl -X POST http://127.0.0.1:8080/orders -d "restaurant_id=1&location_id=6"

## Deploy on AWS

1. Set a billing alert and check the current free tier terms.
2. Create an RDS MySQL instance with public access turned off.
3. Create an Ubuntu EC2 instance in the same VPC.
4. Security groups: EC2 allows SSH (22) and port 8080 from your IP only.
   RDS allows 3306 from the EC2 security group only.
5. On EC2, clone your repo, install the tools
   (`g++ cmake pkg-config mysql-client libmysqlclient-dev`), then load the data:

       mysql -h YOUR_RDS_ENDPOINT -u admin -p < sql/schema.sql
       mysql -h YOUR_RDS_ENDPOINT -u admin -p < sql/seed.sql

6. Create the app user on RDS with `'foodapp'@'%'` and the same GRANT as above.
7. In `.env`, set `DB_HOST` to the RDS endpoint and `HOST=0.0.0.0`.
8. Build and run as above. Open `http://EC2_PUBLIC_IP:8080/restaurants`.

The API has no login and uses plain HTTP, so keep port 8080 limited to your IP.
Stop or delete the resources when you are done.

## Ideas to extend

Assign the nearest delivery partner, add login, add a map page, use Docker.

## Credits

HTTP server: cpp-httplib (MIT licence, see third_party/LICENSE).
