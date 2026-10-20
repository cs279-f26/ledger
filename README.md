# ledger

Petty-cash ledger for a department. Clerks file expense entries; a
supervisor approves them; approved entries are paid out. One process serves
one clerk, whose name the login front end passes with `--clerk`.

```
$ ./ledger --clerk dana
ledger ready (dana)
FILE 1250 taxi to the airport
OK entry 1 filed
SHOW 1
OK 1 dana 1250 "dana: taxi to the airport" pending
APPROVE 1
ERR supervisor only
```

## Commands

| Command | Effect |
|---|---|
| `FILE <cents> <memo>` | files an entry; the receipt line is `<clerk>: <memo>` |
| `SHOW <id>` | prints one entry: amount, receipt line, and state |
| `LIST` | prints every entry |
| `APPROVE <id>` | approves an entry (supervisor only, `--supervisor`) |
| `PAYOUT <id>` | pays an approved entry and prints the transfer reference |
| `QUIT` | ends the session |

Limits: amounts from 1 to 1,000,000 cents; clerk names up to 31 characters;
memos up to 47 characters; at most 64 entries per session.

## Building

`make` builds `./ledger`; `make test` runs the tests.
