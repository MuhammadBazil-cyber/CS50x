import os

from cs50 import SQL
from flask import Flask, flash, redirect, render_template, request, session
from flask_session import Session
from werkzeug.security import check_password_hash, generate_password_hash
from sqlite3 import IntegrityError
from helpers import apology, login_required, lookup, usd

# Configure application
app = Flask(__name__)

# Custom filter
app.jinja_env.filters["usd"] = usd

# Configure session to use filesystem (instead of signed cookies)
app.config["SESSION_PERMANENT"] = False
app.config["SESSION_TYPE"] = "filesystem"
Session(app)

# Configure CS50 Library to use SQLite database
db = SQL("sqlite:///finance.db")


@app.after_request
def after_request(response):
    """Ensure responses aren't cached"""
    response.headers["Cache-Control"] = "no-cache, no-store, must-revalidate"
    response.headers["Expires"] = 0
    response.headers["Pragma"] = "no-cache"
    return response


@app.route("/")
@login_required
def index():
    stocks = db.execute(
        "SELECT symbol, SUM(shares) as total_shares FROM history WHERE user_id = ? GROUP BY symbol HAVING total_shares > 0", session["user_id"]
        )
    cash = db.execute(
        "SELECT cash FROM users WHERE id = ?", session["user_id"]
    )[0]["cash"]

    grand_total = cash
    for stock in stocks:
        quote = lookup(stock["symbol"])
        stock["price"] = quote["price"]
        stock["value"] = stock["total_shares"] * quote["price"]
        grand_total += stock["value"]

    return render_template("index.html", stocks = stocks, cash  =  usd(cash), grand_total = grand_total)

@app.route("/buy", methods=["GET", "POST"])
@login_required
def buy():
    """Buy shares of stock"""
    if request.method == "POST":
        symbol = request.form.get("symbol").upper()
        shares = request.form.get("shares")
    # server side validation of the input
        if not symbol:
            return apology("Please enter a valid symbol")
        elif not shares or not shares.isdigit() or int(shares) <= 0:
            return apology("Please enter valid share details")

        quote = lookup(symbol)
        if quote is None:
            return apology("No such symbol exists")

        price = quote["price"]
        total_cost = price * int(shares)
    # checking if the user even has enough cash to purchase the stock
    # so the end syntax is used because sql query returns a dict and even if it has only one value we still has to use the default syntax to access that
        cash = db.execute("SELECT cash FROM users WHERE id = ?",
                          session["user_id"])[0]["cash"]
        if cash < total_cost:
            return apology("Insufficient funds for the purchase")
        # updating the database for the funds after purchase.
        db.execute(
            "UPDATE users SET cash = cash - ? WHERE id = ?", total_cost, session["user_id"]
        )
    # update history for a later history function.
        db.execute(
            "INSERT INTO history (user_id, symbol, shares, price) VALUES(?, ?, ?, ?)", session["user_id"], symbol, shares, price
        )

    # This will flash or show the confirmation to the user on this next page
        flash(f"Bought {shares} shares of {symbol} costing {usd(total_cost)}.")
        return redirect("/")
    else:
        return render_template("buy.html")


@app.route("/history")
@login_required
def history():

    history = db.execute(
        "SELECT * FROM history WHERE user_id = ? ORDER BY timestamp DESC", session["user_id"]
    )

    return render_template("history.html", history = history)

@app.route("/login", methods=["GET", "POST"])
def login():
    """Log user in"""

    # Forget any user_id
    session.clear()

    # User reached route via POST (as by submitting a form via POST)
    if request.method == "POST":
        # Ensure username was submitted
        if not request.form.get("username"):
            return apology("must provide username", 403)

        # Ensure password was submitted
        elif not request.form.get("password"):
            return apology("must provide password", 403)

        # Query database for username
        rows = db.execute(
            "SELECT * FROM users WHERE username = ?", request.form.get(
                "username")
        )

        # Ensure username exists and password is correct
        if len(rows) != 1 or not check_password_hash(
            rows[0]["hash"], request.form.get("password")
        ):
            return apology("invalid username and/or password", 403)

        # Remember which user has logged in
        session["user_id"] = rows[0]["id"]

        # Redirect user to home page
        return redirect("/")

    # User reached route via GET (as by clicking a link or via redirect)
    else:
        return render_template("login.html")


@app.route("/logout")
def logout():
    """Log user out"""

    # Forget any user_id
    session.clear()

    # Redirect user to login form
    return redirect("/")


@app.route("/quote", methods=["GET", "POST"])
@login_required
def quote():
    """Get stock quote."""
    if request.method == "POST":
        symbol = request.form.get("symbol").upper()
        quote = lookup(symbol)
        if not quote:
            return apology("Invalid symbol", 400)
        else:
            return render_template("quote.html", quote=quote)
    else:
        return render_template("quote.html")


@app.route("/register", methods=["GET", "POST"])
def register():
    """Register user"""
    # first we will clear the session of the previous user for the new user
    session.clear()
    # if the used submits the form
    if request.method == "POST":
        # server side validation for not entrying anything
        if not request.form.get("username"):
            return apology("Please enter a valid username", 400)
        elif not request.form.get("password"):
            return apology("Please enter a valid password", 400)
        elif not request.form.get("confirmation"):
            return apology("Please re-enter the password", 400)
        # check for same password entry
        if request.form.get("password") != request.form.get("confirmation"):
            return apology("Sorry the passwords do not match", 400)
        # if no dublicates then comes the storing process  # if entered correctly, check for dublicates
        try:
            db.execute("INSERT INTO users (username, hash) VALUES (?, ?)", request.form.get(
                "username"), generate_password_hash(request.form.get("password")))
        except ValueError:
            return apology("username already exists", 400)
        # after insertion comes the session making and successfull inserting validation process
        row = db.execute("SELECT id FROM users WHERE username = ?",
                         request.form.get("username"))[0]["id"]
        # if the insertion is a success it will return an id
        if row is not None:
            session["user_id"] = row
        else:
            return apology("Registration unsuccessful", 400)
        return redirect("/")
    else:
        return render_template("register.html")


@app.route("/sell", methods=["GET", "POST"])
@login_required
def sell():
    # getting the stock dict from history
    stock = db.execute("SELECT symbol, SUM(shares) as total_shares FROM history WHERE user_id = ? GROUP BY symbol HAVING total_shares > 0", session["user_id"])

    # submission of the form part
    if request.method == "POST":
        symbol = request.form.get("symbol").upper()
        shares = request.form.get("shares")

        # server-side input validation
        if not symbol:
            return apology("Please enter a valid symbol")
        elif not shares or not shares.isdigit() or int(shares) <= 0:
            return apology("Please enter a positive number of shares to be sold")
        else:
            shares = int(shares)

        for stock in stock:
            if stock["total_shares"] < shares:
                return apology("Insuffcient shares")
            else:
                quote = lookup(symbol)
                if quote is None:
                    return apology("Symbol not found")
                price = quote["price"]
                total_sale = shares * price

                # updating the default users table first
                db.execute("UPDATE users SET cash = cash + ? WHERE id = ?", total_sale, session["user_id"])
                # updating the personal history table
                db.execute("INSERT INTO history (user_id, symbol, shares, price) VALUES (?, ?, ?, ?)", session["user_id"], symbol, -shares, price)
                flash(f"Sold {shares} shares of {symbol} for {usd(total_sale)}!")
                return redirect("/")
        return apology("Symbol not found")
    else:
        return render_template("sell.html", stock = stock)





