# mini bank system (c)

console program that simulates a small bank system with admin, workers and customers

# what is this
i made this project to practice structures, arrays and functions in c.
the program lets you manage customers and workers, and simulate basic banking operations like deposit and transfer.

# features
- admin login (user: admin / pass: 1234)
- add / show / delete customers
- add / show / delete workers
- deposit money
- transfer money between customers
- worker and customer login systems
- admin validation for sensitive actions

# roles
admin:
full access to everything

worker:
can manage customers and do operations
some actions require admin password

customer:
can check balance, deposit and transfer money

# how to run
run the program using your c compiler or IDE (like codeblocks or vs code)

# example
mini bank system
1 admin
2 worker
3 customer
4 exit

choice: 1
admin user: admin
admin pass: 1234

# limits
- data is not saved (everything resets after closing)
- max 100 customers and workers
- simple security (no encryption)
