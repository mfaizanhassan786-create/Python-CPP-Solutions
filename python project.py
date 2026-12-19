# ============================================================
# Pure Functional Bank Ledger System
# No classes, no imports, no modules — built from scratch
# ============================================================

#  Global State (dicts/lists instead of objects) 
ACCOUNTS = {}
TRANSACTIONS = []
AUDIT_LOG = []
NEXT_TX_ID = [1]
NEXT_ACCOUNT_ID = [1000]


# Utility Functions

def make_account_id():
    """Generate next account ID."""
    aid = NEXT_ACCOUNT_ID[0]
    NEXT_ACCOUNT_ID[0] += 1
    return aid


def make_tx_id():
    """Generate next transaction ID."""
    tid = NEXT_TX_ID[0]
    NEXT_TX_ID[0] += 1
    return tid


def now_tick():
    """Monotonic counter standing in for timestamps."""
    AUDIT_LOG.append("TICK")
    return len(AUDIT_LOG)


def log(event, detail=""):
    """Append to audit log."""
    entry = f"[{len(AUDIT_LOG)+1}] {event}: {detail}"
    AUDIT_LOG.append(entry)
    return entry


def validate_amount(amount):
    """Amounts must be positive numbers."""
    if not isinstance(amount, (int, float)):
        return False, "amount must be numeric"
    if amount <= 0:
        return False, "amount must be positive"
    if amount != amount:  # NaN check
        return False, "amount cannot be NaN"
    return True, "ok"


def validate_name(name):
    """Names must be non-empty alphabetic strings."""
    if not isinstance(name, str):
        return False, "name must be a string"
    if len(name.strip()) == 0:
        return False, "name cannot be empty"
    if not name.replace(" ", "").isalpha():
        return False, "name must be alphabetic"
    return True, "ok"


# ---------- Account Operations ----------

def create_account(name, initial_balance=0):
    """Create a new account and return its ID."""
    ok, msg = validate_name(name)
    if not ok:
        log("ACCOUNT_CREATE_FAIL", msg)
        return None, msg

    ok, msg = validate_amount(initial_balance) if initial_balance > 0 else (True, "ok")
    if initial_balance < 0:
        log("ACCOUNT_CREATE_FAIL", "negative balance")
        return None, "initial balance cannot be negative"

    aid = make_account_id()
    ACCOUNTS[aid] = {
        "id": aid,
        "name": name,
        "balance": initial_balance,
        "frozen": False,
        "created_tick": now_tick(),
    }
    log("ACCOUNT_CREATED", f"id={aid} name={name} balance={initial_balance}")
    return aid, "ok"


def freeze_account(aid):
    """Freeze an account so no transactions can occur."""
    if aid not in ACCOUNTS:
        return False, "account not found"
    ACCOUNTS[aid]["frozen"] = True
    log("ACCOUNT_FROZEN", f"id={aid}")
    return True, "ok"


def unfreeze_account(aid):
    """Unfreeze an account."""
    if aid not in ACCOUNTS:
        return False, "account not found"
    ACCOUNTS[aid]["frozen"] = False
    log("ACCOUNT_UNFROZEN", f"id={aid}")
    return True, "ok"


def get_balance(aid):
    """Return current balance."""
    if aid not in ACCOUNTS:
        return None, "account not found"
    return ACCOUNTS[aid]["balance"], "ok"


# ---------- Transaction Operations ----------

def deposit(aid, amount):
    """Deposit money into an account."""
    if aid not in ACCOUNTS:
        return None, "account not found"
    if ACCOUNTS[aid]["frozen"]:
        return None, "account is frozen"

    ok, msg = validate_amount(amount)
    if not ok:
        return None, msg

    tid = make_tx_id()
    ACCOUNTS[aid]["balance"] += amount
    TRANSACTIONS.append({
        "id": tid,
        "type": "deposit",
        "account": aid,
        "amount": amount,
        "tick": now_tick(),
        "status": "completed",
    })
    log("DEPOSIT", f"tx={tid} acct={aid} amount={amount}")
    return tid, "ok"


def withdraw(aid, amount):
    """Withdraw money from an account."""
    if aid not in ACCOUNTS:
        return None, "account not found"
    if ACCOUNTS[aid]["frozen"]:
        return None, "account is frozen"

    ok, msg = validate_amount(amount)
    if not ok:
        return None, msg

    if ACCOUNTS[aid]["balance"] < amount:
        log("WITHDRAW_FAIL", f"insufficient funds acct={aid}")
        return None, "insufficient funds"

    tid = make_tx_id()
    ACCOUNTS[aid]["balance"] -= amount
    TRANSACTIONS.append({
        "id": tid,
        "type": "withdraw",
        "account": aid,
        "amount": amount,
        "tick": now_tick(),
        "status": "completed",
    })
    log("WITHDRAW", f"tx={tid} acct={aid} amount={amount}")
    return tid, "ok"


def transfer(from_aid, to_aid, amount):
    """Atomic transfer between two accounts."""
    if from_aid not in ACCOUNTS or to_aid not in ACCOUNTS:
        return None, "account not found"
    if from_aid == to_aid:
        return None, "cannot transfer to same account"
    if ACCOUNTS[from_aid]["frozen"]:
        return None, "source account frozen"
    if ACCOUNTS[to_aid]["frozen"]:
        return None, "destination account frozen"

    ok, msg = validate_amount(amount)
    if not ok:
        return None, msg

    if ACCOUNTS[from_aid]["balance"] < amount:
        log("TRANSFER_FAIL", f"insufficient funds from={from_aid}")
        return None, "insufficient funds"

    # Atomic: do both sides or neither
    tid = make_tx_id()
    ACCOUNTS[from_aid]["balance"] -= amount
    ACCOUNTS[to_aid]["balance"] += amount
    TRANSACTIONS.append({
        "id": tid,
        "type": "transfer",
        "from": from_aid,
        "to": to_aid,
        "amount": amount,
        "tick": now_tick(),
        "status": "completed",
    })
    log("TRANSFER", f"tx={tid} from={from_aid} to={to_aid} amount={amount}")
    return tid, "ok"


def reverse_transaction(tid):
    """Reverse a completed transaction by creating a counter-transaction."""
    tx = None
    for t in TRANSACTIONS:
        if t["id"] == tid:
            tx = t
            break

    if tx is None:
        return None, "transaction not found"
    if tx["status"] != "completed":
        return None, "transaction not reversible"

    if tx["type"] == "deposit":
        ok, msg = withdraw(tx["account"], tx["amount"])
    elif tx["type"] == "withdraw":
        ok, msg = deposit(tx["account"], tx["amount"])
    elif tx["type"] == "transfer":
        ok, msg = transfer(tx["to"], tx["from"], tx["amount"])
    else:
        return None, "unknown transaction type"

    if ok is None:
        return None, f"reverse failed: {msg}"

    tx["status"] = "reversed"
    log("TRANSACTION_REVERSED", f"original={tid} reversal={ok}")
    return ok, "ok"


# ---------- Query / Reporting ----------

def list_accounts():
    """Return all accounts as a sorted list of dicts."""
    result = []
    for aid in sorted(ACCOUNTS):
        result.append(dict(ACCOUNTS[aid]))
    return result


def transaction_history(aid=None):
    """Return transactions, optionally filtered by account."""
    if aid is None:
        return list(TRANSACTIONS)
    history = []
    for t in TRANSACTIONS:
        if t.get("account") == aid or t.get("from") == aid or t.get("to") == aid:
            history.append(t)
    return history


def total_balance():
    """Sum of all account balances."""
    total = 0
    for aid in ACCOUNTS:
        total += ACCOUNTS[aid]["balance"]
    return total


def account_summary(aid):
    """Return a summary dict for one account."""
    if aid not in ACCOUNTS:
        return None
    txns = transaction_history(aid)
    total_in = 0
    total_out = 0
    for t in txns:
        if t["type"] == "deposit" and t["account"] == aid:
            total_in += t["amount"]
        elif t["type"] == "withdraw" and t["account"] == aid:
            total_out += t["amount"]
        elif t["type"] == "transfer":
            if t["to"] == aid:
                total_in += t["amount"]
            elif t["from"] == aid:
                total_out += t["amount"]
    return {
        "id": aid,
        "name": ACCOUNTS[aid]["name"],
        "balance": ACCOUNTS[aid]["balance"],
        "frozen": ACCOUNTS[aid]["frozen"],
        "tx_count": len(txns),
        "total_in": total_in,
        "total_out": total_out,
    }


def audit_report():
    """Return formatted audit log."""
    lines = []
    for entry in AUDIT_LOG:
        lines.append(entry)
    return "\n".join(lines)


#Simple Graph: Shortest Transfer Chain

def find_transfer_chain(start_aid, end_aid):
    """BFS over transaction graph — find shortest chain of transfers."""
    if start_aid not in ACCOUNTS or end_aid not in ACCOUNTS:
        return None

    # Build adjacency: from -> list of (to, tx_id, amount)
    graph = {}
    for aid in ACCOUNTS:
        graph[aid] = []
    for t in TRANSACTIONS:
        if t["type"] == "transfer" and t["status"] == "completed":
            graph[t["from"]].append((t["to"], t["id"], t["amount"]))

    # BFS
    queue = [(start_aid, [])]
    visited = set()
    while queue:
        current, path = queue.pop(0)
        if current in visited:
            continue
        visited.add(current)

        if current == end_aid:
            return path

        for nxt, tid, amt in graph.get(current, []):
            if nxt not in visited:
                queue.append((nxt, path + [(current, nxt, tid, amt)]))

    return None


# Test / Demo

def run_demo():
    print("=== Functional Bank Ledger Demo ===\n")

    # Create accounts
    a1, _ = create_account("Alice", 1000)
    a2, _ = create_account("Bob", 500)
    a3, _ = create_account("Carol", 0)
    print(f"Created accounts: {a1}, {a2}, {a3}\n")

    # Basic operations
    deposit(a1, 250)
    withdraw(a2, 100)
    transfer(a1, a3, 400)
    transfer(a2, a3, 200)
    transfer(a3, a1, 50)
    print("Transactions completed.\n")

    # Failed operations
    _, msg = withdraw(a3, 999999)
    print(f"Expected failure: {msg}")
    _, msg = transfer(a1, a1, 10)
    print(f"Expected failure: {msg}\n")

    # Freeze
    freeze_account(a2)
    _, msg = withdraw(a2, 10)
    print(f"Frozen account: {msg}")
    unfreeze_account(a2)

    # Reverse a transaction
    tid, _ = deposit(a3, 100)
    print(f"\nDeposited 100 to Carol, tx={tid}")
    reverse_transaction(tid)
    print(f"Reversed tx={tid}\n")

    # Reports
    print("--- Accounts ---")
    for acc in list_accounts():
        print(f"  ID {acc['id']}: {acc['name']} = {acc['balance']}")

    print(f"\nTotal bank balance: {total_balance()}")

    print("\n--- Account Summaries ---")
    for aid in [a1, a2, a3]:
        s = account_summary(aid)
        print(f"  {s['name']}: in={s['total_in']} out={s['total_out']} "
              f"txns={s['tx_count']} bal={s['balance']}")

    print("\n--- Transfer Chain (Alice -> Carol) ---")
    chain = find_transfer_chain(a1, a3)
    if chain:
        for step in chain:
            print(f"  {step[0]} -> {step[1]} (tx={step[2]}, amount={step[3]})")

    print(f"\n--- Audit Log ({len(AUDIT_LOG)} entries) ---")
    print(audit_report())


def read_integer(prompt):
    """Read an integer from the user, repeating until the input is valid."""
    while True:
        try:
            return int(input(prompt))
        except ValueError:
            print("Please enter a whole number.")


def read_amount(prompt, allow_zero=False):
    """Read a valid amount from the user."""
    while True:
        try:
            amount = float(input(prompt))
        except ValueError:
            print("Please enter a number.")
            continue

        if allow_zero and amount == 0:
            return amount
        ok, message = validate_amount(amount)
        if ok:
            return amount
        print(f"Invalid amount: {message}.")


def run_interactive():
    """Run the bank ledger menu and accept operations from the user."""
    actions = {
        "1": "Create account",
        "2": "Deposit",
        "3": "Withdraw",
        "4": "Transfer",
        "5": "Check balance",
        "6": "List accounts",
        "7": "Transaction history",
        "8": "Freeze account",
        "9": "Unfreeze account",
        "10": "Reverse transaction",
        "11": "Account summary",
        "12": "Find transfer chain",
        "13": "Show audit log",
        "0": "Exit",
    }

    print("=== Bank Ledger ===")
    while True:
        print("\n" + "\n".join(f"{key}. {label}" for key, label in actions.items()))
        choice = input("Choose an option: ").strip()
        if choice == "0":
            print("Goodbye.")
            break
        if choice not in actions:
            print("Please choose a listed option.")
            continue

        if choice == "1":
            name = input("Account holder name: ")
            initial_balance = read_amount("Initial balance (enter 0 for none): ", allow_zero=True)
            aid, message = create_account(name, initial_balance)
            if aid is None:
                print(f"Could not create account: {message}.")
            else:
                print(f"Account created. ID: {aid}.")
        elif choice in ("2", "3"):
            aid = read_integer("Account ID: ")
            amount = read_amount("Amount: ")
            result, message = deposit(aid, amount) if choice == "2" else withdraw(aid, amount)
            if result is None:
                print(f"Operation failed: {message}.")
            else:
                print(f"Transaction completed. ID: {result}.")
        elif choice == "4":
            from_aid = read_integer("Source account ID: ")
            to_aid = read_integer("Destination account ID: ")
            amount = read_amount("Amount to transfer: ")
            tid, message = transfer(from_aid, to_aid, amount)
            if tid is None:
                print(f"Transfer failed: {message}.")
            else:
                print(f"Transfer completed. Transaction ID: {tid}.")
        elif choice == "5":
            aid = read_integer("Account ID: ")
            balance, message = get_balance(aid)
            print(f"Balance: {balance}" if balance is not None else f"Could not check balance: {message}.")
        elif choice == "6":
            accounts = list_accounts()
            if not accounts:
                print("There are no accounts yet.")
            for account in accounts:
                status = "frozen" if account["frozen"] else "active"
                print(f"ID {account['id']}: {account['name']} | balance={account['balance']} | {status}")
        elif choice == "7":
            aid = read_integer("Account ID (enter 0 for all accounts): ")
            history = transaction_history(None if aid == 0 else aid)
            if history:
                for transaction in history:
                    print(transaction)
            else:
                print("No transactions found.")
        elif choice in ("8", "9"):
            aid = read_integer("Account ID: ")
            result, message = freeze_account(aid) if choice == "8" else unfreeze_account(aid)
            if result:
                print("Account frozen." if choice == "8" else "Account unfrozen.")
            else:
                print(f"Operation failed: {message}.")
        elif choice == "10":
            tid = read_integer("Transaction ID to reverse: ")
            reversal_id, message = reverse_transaction(tid)
            if reversal_id is None:
                print(f"Could not reverse transaction: {message}.")
            else:
                print(f"Transaction reversed. Reversal ID: {reversal_id}.")
        elif choice == "11":
            aid = read_integer("Account ID: ")
            summary = account_summary(aid)
            if summary is None:
                print("Account not found.")
            else:
                print(summary)
        elif choice == "12":
            start_aid = read_integer("Starting account ID: ")
            end_aid = read_integer("Destination account ID: ")
            chain = find_transfer_chain(start_aid, end_aid)
            if chain is None:
                print("Account not found.")
            elif not chain:
                if start_aid == end_aid:
                    print("The start and destination accounts are the same.")
                else:
                    print("No transfer chain found.")
            else:
                for step in chain:
                    print(f"{step[0]} -> {step[1]} (transaction={step[2]}, amount={step[3]})")
        elif choice == "13":
            report = audit_report()
            print(report if report else "The audit log is empty.")


if __name__ == "__main__":
    try:
        run_interactive()
    except EOFError:
        print("\nInput ended. Goodbye.")