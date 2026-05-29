# SplitIt: Debt Simplifier CLI

SplitIt is a lightweight C++/Java command-line application that helps groups settle shared expenses using the minimum number of money transfers possible.

## How It Works

The solution consists of two major parts:

---

## 1. Net Balance Tracking

The application stores each person's net balance using a:

```cpp
unordered_map<string, long long> balance;
```

or in Java:

```java
HashMap<String, Integer> Balance
```

For every transaction:

- The sender's balance decreases.
- The receiver's balance increases.

This allows us to store only the final net amount for each person instead of tracking every individual debt chain.

### Meaning of Balance

- **Negative Balance** → Person needs to pay money.
- **Positive Balance** → Person should receive money.
- **Zero Balance** → Already settled.

---

## 2. Greedy Settlement Using Priority Queues

After calculating net balances, the balances are divided into two priority queues:

### Payer Queue

Contains people with negative balances.

These people need to pay money.

### Receiver Queue

Contains people with positive balances.

These people should receive money.

The queues help efficiently select:

- The person who owes the most.
- The person who should receive the most.

---

# Settlement Logic

The settlement process works greedily:

1. Take the top payer and top receiver.
2. Transfer the minimum possible amount between them.
3. Update both balances.
4. If someone still has remaining balance, push them back into the queue.
5. Repeat until all balances become zero.

This approach removes unnecessary intermediate transactions and significantly reduces the total number of money transfers.

---

# Example

Instead of:

```text
Tom → Jerry → Spike
```

The algorithm simplifies it to:

```text
Tom → Spike
```

This removes unnecessary middle transactions.

---

# Time Complexity

- Balance Calculation: **O(N)**
- Heap Operations: **O(P log P)**

Where:

- `N` = number of transactions
- `P` = number of people

Overall complexity:

```text
O(N + P log P)
```

which is highly efficient for large inputs.

---

# Features

- Add transactions between people
- View current balances
- Minimize total cash flow
- Settle debts optimally
- Interactive CLI-based interface
- Efficient heap-based greedy algorithm
