# Chapter 0. How to store data smartly

## Thinking logically

### A social media app

Imagine how a social media app works behind the scenes. Users write posts, leave comments, and follow one another.

- When you open the app, you see **posts** in your feed from newest to oldest.
- You can leave **comments** on a post and reply to other comments.
- You can follow other users, and other users can follow you. The people who follow you are your **followers**.

### How should we store posts?

Suppose everyone sees the same posts in the same order, newest first. Each post can store a link to the next older post so the app knows what to show as you scroll.

When a new post arrives, the app links it to the current first post, then makes the new post the start of the feed. The links between older posts stay the same.

### How should we store comments?

Replies appear under the comment they respond to. To make them easy to find, we can keep a list of replies with each comment. Each reply can have its own list of replies, too.

### How should we store follower information?

Your profile shows both the people you follow and the people who follow you. Suppose we store only a list of the people each user follows. To find your followers, the app would have to check every user’s list to see whether you are on it.

We can save that work by keeping both lists for each user. When you follow Mina, the app adds Mina to the list of people you follow and adds you to Mina’s list of followers.

### What does efficiency mean?

Should the app count your followers every time someone views your profile?

It could store your follower count and update it whenever someone follows or unfollows you. This saves the work of counting everyone again, but it requires extra storage. To decide which approach is more efficient, we need to consider both work and storage.

### How do we measure work?

To count your followers from the list, the app checks each item once. With 10 followers, it checks 10 items. With 1,000 followers, it checks 1,000 items. The amount of work grows in proportion to the number of followers.

In general, we measure work by asking how it changes as the amount of data grows.

### How do we measure storage?

How much more storage do we need as the amount of data grows?

To record *who* follows you, we need one item per follower. The amount of storage required for the list grows in proportion to the number of followers.

To record *how many* followers you have, we can use a single fixed-size integer. The integer uses the same amount of storage whether you have 10 followers or 1,000.

### How do we express this growth?

Let `n` be the number of followers you have. We use the word *cost* for either the work a task requires or the storage it uses. Big O notation gives an upper bound on how that cost grows as `n` increases.

We write `O(n)` if the cost is at most a constant multiple of `n` for all sufficiently large values of `n`.

In plain terms, the constant multiple means we ignore how long a single check takes. Whether each check takes one step or five, the work still doubles when `n` doubles. *Sufficiently large* means we care about how the cost grows once there is a lot of data. With only a few followers, any approach is fast.

Counting the followers on your list takes `O(n)` work. The list requires `O(n)` storage.

We write `O(1)` if the cost stays within a fixed bound as `n` grows. Reading a stored follower count takes `O(1)` work, and the count itself requires `O(1)` storage. When someone follows or unfollows you, changing the count by one adds only `O(1)` work on top of updating the lists.

### How do we weigh work against storage?

Both approaches store the same list of followers. If we keep just the list, the app does `O(n)` work each time it displays your follower count. If we also store the count, the app uses `O(1)` extra storage and does `O(1)` work to read it.

If you have many followers and people view your profile often, storing one extra number saves the app a lot of repeated work.

### What is a data structure?

A chain of posts, a comment’s list of replies, and a user’s two lists with a stored follower count are all examples of a data structure, a way of organizing stored data for a task.

## Glossary

### Data

Information a computer program processes, such as usernames, text, numbers, or passwords.

### Data structure

A way of organizing stored data to suit the tasks a program needs to perform. The best choice depends on the form of the data and how the program uses it.

### Efficiency

A measure of how much work and storage a task requires. There is often a trade-off between doing less work and using less storage.

### Big O notation

A way to express an upper bound on how much work or storage a task needs as the amount of data grows. Growth in work is called *time complexity* and growth in storage is called *space complexity*.

### O(1)

Pronounced “O of one.” The cost stays within a fixed bound as `n`, the amount of data, grows.

### O(n)

Pronounced “O of n.” For all sufficiently large values of `n`, the cost is at most a constant multiple of `n`, where `n` is the amount of data.

### List

An ordered collection of items. Chapter 1 keeps the items together in one place. Chapter 7 links each item to the next.

## Check your understanding

Think about the social media app from this chapter.

1. Mina’s post is first in the feed. Jun publishes a new post. Which post should the new one link to? Does the link in Mina’s post change?
2. Jun starts following Mina. Which two lists should the app update? What happens to Mina’s stored follower count?
3. Mina has 1,000 followers. Her profile is viewed three times. If the app counts her followers on each view, how many list items does it check in all? How many times would it read a stored count?
4. For `n` followers, compare the two methods in question 3 using Big O notation. How much work does each take to display the count once? How much storage does each need?
5. A comment shows “12 replies” even when the replies are hidden. How could the app show that number without counting the replies each time? When should it update the number?

Answers

1. Jun’s post goes first and links to Mina’s post. The link in Mina’s post stays the same.
2. Add Mina to the list of people Jun follows and Jun to Mina’s list of followers. Increase Mina’s stored follower count by one.
3. The app checks 1,000 items on each of three views, for a total of 3,000 checks. With a stored count, it reads one number per view, for a total of three reads.
4. Counting from the list takes `O(n)` work per view. Reading the stored count takes `O(1)` work. Both methods use `O(n)` storage for the list. Storing the count adds one fixed-size integer, which takes `O(1)` extra storage.
5. Store the number of direct replies with the comment. Add one when someone posts a direct reply and subtract one when someone deletes a direct reply.

# Chapter 1. Keeping data together in one place

## Thinking logically

### Why keep data together?

When we need to do the same thing to every item, keeping the items together makes it easy to process them one by one. Let’s set aside enough storage in advance and store the items side by side, starting on the left.

### What information should we keep track of?

If we record how many items we have stored, we can tell where the data ends and the unused slots begin. Like the stored follower count in Chapter 0, this number also saves us from counting the items each time.

### How do we add an item?

To add an item at the end, put it right after the last item. To add one in the middle, move the item at that position and all the items after it one slot to the right. Store the new item in the slot that opens up.

### What should we check before adding an item?

Compare the number of stored items with the total capacity to see if there is room for one more. Then check that the items will still line up from the left with no gaps.

### How do we read the item at position `i`?

Go straight to slot `i` and read the value stored there.

### How do we find an item by value?

Start at the beginning and check one item at a time until we find a match or reach the end. A list can hold the same value more than once, and this search stops at the first one.

### How do we delete an item?

Move every item after the deleted item one slot to the left to close the gap.

### What happens when we run out of storage?

In this chapter, we stop adding items when all the slots are full. A more advanced approach is to set aside a larger block of storage and move all the items into it.

## Calculating efficiency

### Storage efficiency

Let `n` be the number of stored items and `c` the capacity. The array occupies all `c` slots even when it holds a single item, so the list uses `O(c)` storage, not `O(n)`. Chapter 0 counted one item per follower. Here we count every slot we set aside, used or not.

### Adding an item

Adding an item at the end takes `O(1)` work because nothing has to move. Adding one at the front moves all `n` items and takes `O(n)` work. If all insertion positions are equally likely, we move half the items on average. That still takes `O(n)` work.

### Reading the item at position `i`

Reading the item at position `i` takes `O(1)` work because we can go straight to slot `i`. Changing the item takes `O(1)` work for the same reason.

### Finding an item by value

If the first item matches, we check just one item, which takes `O(1)` work. If the first match is at the end or there is no match, we check all `n` items, which takes `O(n)` work. If the first match is equally likely to be at any position, a successful search takes `(n + 1) / 2` checks on average. This is `O(n)` work.

### Deleting an item

Deleting the last item takes `O(1)` work because nothing has to move. Deleting the first item moves the remaining `n - 1` items and takes `O(n)` work. If all positions are equally likely, we move `(n - 1) / 2` items on average. This is also `O(n)` work.

## Glossary

### Contiguous storage

Storage in which the slots sit next to one another with no gaps. This is also called contiguous memory. The slots occupy consecutive memory locations. When storage is split into separate pieces, reading the item at position `i` can be more complicated.

### Array

A block of contiguous storage with its slots numbered in order. A computer uses a memory address to read or write a value. In an array, the address increases by the same amount from one slot to the next, so we can calculate a slot’s address from its number. Every slot holds the same type of value, so every slot takes the same number of bytes. For example, if slot `0` is at address `1000` and each slot takes 4 bytes, slot `i` is at address `1000 + 4 × i`.

### List

An ordered collection of items, as in Chapter 0. Because the items are in order, we can refer to the item at position `i`. A list is also called a sequence.

### Array list

A list implemented with an array. It is also called an array-based list, and the name is sometimes written as ArrayList. An array list usually keeps its items together at the beginning of the array.

### Index

A number that identifies a slot in an array. Indices often start at 0. An index is also called a subscript or a position.

### Item

A single value stored in an array or list. Also called an element or an entry.

### Size

The number of items currently stored in a data structure. Also called the item count or list length. In programming, the word “size” can also refer to the number of bytes a block of storage occupies.

### Capacity

The maximum number of items an array can hold. Also called the allocated slot count.

## The array list rule

### What rule must an array list follow?

Store the items from the beginning of the array with no gaps. If the list contains `size` items, only slots `0` through `size - 1` belong to the list. Ignore any values left in the slots after them.

### Why is this rule useful?

We can use an item’s position in the list to calculate where it is stored.

### How do we keep the rule when adding an item?

If there is room, we can add an item anywhere from the first slot through the slot just after the last item. To make room in the middle, move the item at the chosen position and all the items after it one slot to the right.

### How do we keep the rule when deleting an item?

Move every item after the deleted item one slot to the left to fill the gap.

### Does the rule hold at the boundaries?

- When the list is empty, the first slot is the only place we can add an item. We can store it there without moving anything.
- When we add an item at the end, we put it just after the last item. Nothing needs to move.
- When we delete the last item, we only need to decrease the count. If it was the only item, the count drops to zero and the list is empty.
- When the list is full, there is no room for another item, so we leave the list as it is.

In every case, the items still occupy consecutive slots starting at the beginning of the array.

### What happens if we break the rule?

If there is a gap, the item at position `i` in the list might no longer be in slot `i`. We lose the direct link between an item’s position and its location in memory. The item count alone can no longer tell us which slots hold data and which are unused.

### What if we can’t carry out a request?

This chapter uses three approaches, depending on the operation.

- Before adding, changing, or deleting an item, we check whether we can do so. If a check fails, we leave the data unchanged, so the rule still holds. We could have each function tell the caller whether it succeeded. To keep things simple, the functions in this chapter skip that step.
- If a search finds no match, we return `-1`. A position can never be negative, so the caller can tell that the search failed.
- When we read an item, any integer could be the stored value. That leaves no integer we can use to signal failure, so we assume the caller supplies a valid position.

## Coding plan

### Creating an array and storing data

- Choose a capacity and create an array with that many slots.
- Store the initial values in order, starting with the first slot.
- Record the capacity of the array.
- Record the number of items stored.

To keep the code simple, we create the array and the variables for its capacity and item count outside the functions. All the functions share these three variables, so this version can manage only one list at a time.

### Adding an item at a given position

- Check that the array has room and that adding the item at the chosen position will leave no gaps. If either check fails, do nothing.
- Move the item at that position and all the items after it one slot to the right.
- Store the new item in the slot that opens up.
- Increase the item count by one.

Start with the rightmost item and work back toward the insertion position. If we started on the left, we would overwrite the next value we need to move.

### Reading an item at a given position

- Assume the requested position holds an item in the list.
- Read the value in the corresponding array slot.

As the rule section explains, this read function cannot signal failure, so the caller must supply a valid position. If the position is past the last item but still inside the array, the function reads an unused slot. It may return the initial `0` or a value left over after a deletion. C does not require a bounds check, and reading outside the array has undefined behavior. The program may read unrelated memory or crash.

### Changing an item at a given position

- Check that the position holds an item in the list. If the check fails, do nothing.
- Replace the value at that position with the new value.

### Finding an item by value

- Receive the value to look for in `target`.
- Start at `i = 0`. While `i < size`, compare each item with `target`.
- As soon as the values match, return `i` and end the function.
- If the loop finishes without a match, return `-1` to signal that the value was not found.

### Deleting an item at a given position

- Check that the position holds an item in the list. If the check fails, do nothing.
- Move every item after that position one slot to the left.
- Decrease the item count by one.

Start with the item immediately to the right of the gap and work toward the end. If we started with the rightmost item, we would overwrite the next value we need to move.


## C code

### Creating an array and storing data

```c
/* Create the array and store the initial values */
int array[6] = {100, 200, 300, 400, 500, 0};

/* Record the capacity */
int array_capacity = 6;

/* Set the item count */
int size = 5;
```

### Adding an item at a given position

```c
void add_data(int pos, int data) {
        /* Check the item count, capacity, and insertion position */
        if (size < array_capacity && pos >= 0 && pos <= size) {

                /* Move the items one slot to the right */
                for (int i = size - 1; i >= pos; i -= 1) {
                        array[i + 1] = array[i];
                }

                /* Store the new item */
                array[pos] = data;

                /* Increase the item count */
                size += 1;
        }
}
```

### Reading an item at a given position

```c
/* The caller must ensure that pos >= 0 && pos < size */
int read_data(int pos) {

        /* Read the item */
        return array[pos];
}
```

### Changing an item at a given position

```c
void change_data(int pos, int data) {

        /* Check the position against the item count */
        if (pos >= 0 && pos < size) {

                /* Change the item */
                array[pos] = data;
        }
}
```

### Finding an item by value

```c
int find_data(int target) {
        for (int i = 0; i < size; i += 1) {
                if (array[i] == target) {
                        return i;
                }
        }
        return -1;
}
```

### Deleting an item at a given position

```c
void delete_data(int pos) {

        /* Check the position against the item count */
        if (pos >= 0 && pos < size) {

                /* Move the items one slot to the left */
                for (int i = pos + 1; i < size; i += 1) {
                        array[i - 1] = array[i];
                }

                /* Decrease the item count */
                size -= 1;
        }
}
```

### Running the program

```c
int main(void) {
        /* array holds 100, 200, 300, 400, 500, 0 and size is 5 */

        /* Change the value at index 1 to 150 */
        change_data(1, 150);
        /* array holds 100, 150, 300, 400, 500, 0 and size is 5 */

        /* Find 300 */
        int found_pos = find_data(300);
        /* found_pos is 2 */

        /* Delete the item at index 1 */
        delete_data(1);
        /* array holds 100, 300, 400, 500, 500, 0 and size is 4 */
        /* The 500 at index 4 is not erased, but size is 4, so we ignore it */

        /* Add 250 at index 1 */
        add_data(1, 250);
        /* array holds 100, 250, 300, 400, 500, 0 and size is 5 */

        /* Read the item at index 1 */
        int data = read_data(1);
        /* data is 250 */

        return 0;
}
```

## Check your understanding

Each question starts with `array` holding 100, 200, 300, 400, 500, 0 and `size` equal to 5, unless it says otherwise.

1. What do `array` and `size` hold after `add_data(0, 50)`? How many items moved?
2. What do they hold after `add_data(5, 600)`? How many items moved?
3. Right after question 2, what does `add_data(2, 700)` change?
4. What does `delete_data(5)` change?
5. Suppose the list holds one item, 100, so `size` is 1. What do slot `0` and `size` hold after `delete_data(0)`?

Answers

1. `array` holds 50, 100, 200, 300, 400, 500 and `size` is 6. All five items moved.
2. `array` holds 100, 200, 300, 400, 500, 600 and `size` is 6. Nothing moved.
3. Nothing. The array is full, so the check fails.
4. Nothing. Index 5 holds no item, so the check fails and `size` stays 5.
5. `size` is 0. Slot `0` still holds 100, but it is no longer part of the list.

## New C syntax explained

Readers who already know C can skip this section.

### Writing a comment `/* comment */`

C ignores the text between `/*` and `*/`. We call this text a comment. It explains the code to the people who read it.

### Creating a variable `int name;`

A variable is a storage location with a name. The type `int` tells C that the location holds an integer. For example, `int pos;` reserves storage for one integer and names it `pos`. We can also give a variable an initial value when we create it, as in `int size = 5;`.

### Storing a value `=`

The assignment operator `=` stores the value on the right in the variable on the left. For example, `pos = 1;` stores `1` in `pos`.

### Increasing or decreasing a value `+=`, `-=`

These operators change the value of a variable by the amount on the right. For example, `size += 1;` increases `size` by `1`, and `size -= 1;` decreases it by `1`.

### Creating an array `[capacity]`

To create an array in C, put square brackets `[]` after its name. Write the maximum number of items inside the brackets. For example, `int array[6];` reserves six consecutive slots for integers. The number of slots is fixed, so we choose the capacity when we create the array.

### Giving an array initial values `= {values}`

To give an array initial values, list them in order inside braces, separated by commas, as in `= {100, 200, 300}`. The first value goes into slot `0`, the second into slot `1`, and so on. If the list is shorter than the array, C fills the remaining slots with zeros. For example, `int array[6] = {100, 200, 300, 400, 500, 0};` stores `100`, `200`, `300`, `400`, `500`, and `0` in the six slots.

### Accessing an item `[index]`

After creating an array, use square brackets to read or change an item. Put its index inside the brackets. C counts from `0`, so `array[0]` accesses the first slot and `array[i]` accesses slot `i`. To write to a slot, put the array name and index on the left of `=`, as in `array[1] = 150;`.

### Comparing values `<`, `<=`, `>=`, `==`

A comparison gives a true or false result. The expression `a < b` tests whether `a` is less than `b`. Use `a <= b` for less than or equal to, `a >= b` for greater than or equal to, and `a == b` for equality. Remember that `=` stores a value and `==` tests whether two values are equal.

### Checking multiple conditions `&&`

The operator `&&` joins two conditions. The result is true only when both conditions are true. For example, `pos >= 0 && pos < size` is true only when `pos` is at least `0` and less than `size`.

### Running code conditionally `if (condition) { statements }`

If the condition in parentheses is true, the computer runs the statements inside the braces `{}`. If the condition is false, it skips them. For example, `if (pos < size) { statements }` runs the statements only when `pos` is less than `size`.

### Repeating statements `for (start; condition; update) { statements }`

A `for` loop runs the start step once. It then checks the condition. If the condition is true, it runs the statements inside the braces, performs the update, and checks again. For example, `for (int i = 0; i < size; i += 1) { statements }` starts `i` at `0` and increases it by `1` after each pass. The loop continues while `i` is less than `size`. The variable `i` created here is available only inside this loop.

### Defining a function `int name(int parameter) { statements }`

A function gives a group of statements a name so we can run them whenever we need them. The variables inside the parentheses receive the values the function needs. We call these variables parameters and separate them with commas. The first `int` says that the function returns an integer. For example, `int find_data(int target) { statements }` defines a function called `find_data` that takes an integer `target` and returns an integer. To call it, put the value to pass inside parentheses after its name, as in `find_data(300)`. A variable created outside the functions is available to all the functions that follow it. Parameters and variables created inside a function are local to that function.

### Returning a value `return`

A `return` statement ends the function and sends the value that follows `return` back to the caller. Even inside a loop, it exits the entire function immediately. For example, `return -1;` returns `-1` and ends the function.

### Functions that return no value `void`

Writing `void` before a function’s name means the function returns no value. For example, `void change_data(int pos, int data) { statements }` takes two integers, performs its task, and returns no value.

### Starting the program `int main(void) { statements }`

When we run the program, execution begins in `main`. It runs the statements inside the braces from top to bottom. The `void` inside the parentheses means that `main` has no parameters. The final `return 0;` ends the program and signals that it finished successfully.
