from fastapi import FastAPI

app = FastAPI()

products = {
    1: {"name": "Laptop", "stock": 5, "price": 50000},
    2: {"name": "Mouse", "stock": 10, "price": 1000}
}


def process_order(order_items):

    total = 0

    for item in order_items:

        product_id = item["product_id"]
        quantity = item["quantity"]

        if product_id not in products:
            return {"error": "Product not found"}

        product = products[product_id]

        if product["stock"] < quantity:
            return {"error": "Insufficient stock"}

        total += product["price"] * quantity

    for item in order_items:
        products[item["product_id"]]["stock"] -= item["quantity"]

    return {"message": "Order successful", "total": total}


@app.post("/orders")
def create_order(order_items: list[dict]):

    return process_order(order_items)