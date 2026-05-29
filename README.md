# SplitIt: Debt Simplifier CLI

SplitIt is a lightweight Java command-line app that helps a group settle shared expenses with the minimum number of money transfers possible.

## How It Works

My code has 2 main parts:

### 1. Net balance tracking

The app stores everyone in a `HashMap<String, Integer>` called `Balance`.

- If a person pays money, their balance decreases because money is being reduced for them.
- If a person receives money, their balance increases.

This means we don't need to remember each transaction only net amoumt.

### 2. Greedy settlement with priority queues

When you choose to settle, we split `Balance HashMap` into two `Priority Queues`:

- `give` queue: people with negative balance, meaning they will get money because they gave it before to someone.
- `take` queue: people with positive balance, meaning they will give money ( So we take from them).

`Give` queue follow min-heap(smallest at top) and `Take` queue follow max-heap.

## Settlement Logic

The settlement step works like this:

1. Take the top from `Take` (+ve balance) queue and from `Give`(-ve balance) queue.
2. Find the smaller amount between what one owes and what the other is owed.
3. Transfer that amount.
4. Update both balances.
5. Put them back into the queue if they still have a remaining balance.
6. Repeat until the balances becomes zero.

This greedy strategy reduces the total number of transactions needed to settle transaction.

## Features

- Add new transactions between two people.
- View the current balance map.
- Settle all debts optimally.
- Clear balances after settlement.
