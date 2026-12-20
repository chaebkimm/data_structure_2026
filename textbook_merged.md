# Chapter 0. How to Store Data Smartly

## Thinking Logically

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

Your profile shows both the people you follow and the people who follow you. Suppose we store only a list of the people each user follows. To find your followers, the app would have to check every user's list to see whether you are on it.

We can save that work by keeping both lists for each user. When you follow Mina, the app adds Mina to the list of people you follow and adds you to Mina's list of followers.

### What does efficiency mean?

Should the app count your followers every time someone views your profile?

It could store your follower count and update it whenever someone follows or unfollows you. This saves the work of counting everyone again, but it requires extra storage. To decide which approach is more efficient, we need to consider both work and storage.

### How do we measure work?

To count your followers from the list, the app checks each entry once. With 10 followers, it checks 10 entries. With 1,000 followers, it checks 1,000 entries. The amount of work grows in proportion to the number of followers.

In general, we measure work by asking how it changes as the amount of data grows.

### How do we measure storage?

How much more storage do we need as the amount of data grows?

To record *who* follows you, we need one entry per follower. The amount of storage required for the list grows in proportion to the number of followers.

To record *how many* followers you have, we can use a single fixed-size integer. The integer uses the same amount of storage whether you have 10 followers or 1,000.

### How do we express this growth?

Let `n` be the number of followers you have. We use the word *cost* for either the work a task requires or the storage it uses. Big O notation gives an upper bound on how that cost grows as `n` increases.

We write `O(n)` if the cost is at most a constant multiple of `n` for all sufficiently large values of `n`. Counting the followers on your list takes `O(n)` work. The list requires `O(n)` storage.

We write `O(1)` if the cost stays within a fixed bound as `n` grows. Reading a stored follower count takes `O(1)` work, and the count itself requires `O(1)` storage. When someone follows or unfollows you, changing the count by one adds only `O(1)` work on top of updating the lists.

### How do we weigh work against storage?

Both approaches store the same list of followers. If we keep just the list, the app does `O(n)` work each time it displays your follower count. If we also store the count, the app uses `O(1)` extra storage and does `O(1)` work to read it.

If you have many followers and people view your profile often, storing one extra number saves the app a lot of repeated work.

A chain of posts, a comment's list of replies, and a user's two lists with a stored follower count are all examples of a data structure, a way of organizing stored data for a task.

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

Pronounced "O of one." The cost stays within a fixed bound as `n`, the amount of data, grows.

### O(n)

Pronounced "O of n." For all sufficiently large values of `n`, the cost is at most a constant multiple of `n`, where `n` is the amount of data.

### List

An ordered collection of entries. Chapter 1 keeps the entries together in one place. Chapter 7 links each entry to the next.

# Chapter 1. Keeping data together in one place

## Thinking logically

### Why keep data together?

When we need to do the same thing to every item, keeping the items together makes it easy to process them one by one. Let’s reserve enough slots in advance and fill them from left to right without leaving any gaps.

### What information should we keep track of?

If we record how many items we have stored, we can tell where the data ends and the unused slots begin.

### How do we add data?

To add an item at the end, put it in the first unused slot. To insert an item in the middle, move everything from the insertion position onward one slot to the right. Put the new item in the slot that opens up.

### What should we check before adding an item?

First, compare the number of stored items with the array's capacity to see whether there is room for one more. Then check that the insertion position is valid.

### What happens when the array is full?

The array has a fixed capacity. Once it is full, we cannot add another item. We could set aside a larger block of memory and copy the items into it, but this chapter covers only fixed-capacity arrays.

### How do we read an item at a given position?

Calculate the memory address from the position and go straight to that address.

### How do we find an item by value?

Start at the beginning and check one item at a time until we find a match or reach the end of the list.

### How do we delete an item?

Move every item after the deleted item one slot to the left to close the gap.

## Calculating efficiency

### Storage efficiency

The array reserves storage for its full capacity, regardless of how many items it holds. If the capacity is much larger than the number of items we need to store, many slots go unused.

### Adding an item

Let `n` be the number of stored items. If the array has room, adding an item at the end takes `O(1)` work because nothing has to move. Inserting at the front moves all `n` items and takes `O(n)` work. If all insertion positions are equally likely, we move half the items on average. This is still `O(n)` work.

### Reading an item by position

Reading an item by position takes `O(1)` work. The slots are contiguous and each holds the same number of bytes. To find the address of a slot, multiply its zero-based index by the number of bytes per slot and add the result to the starting address of the array.

### Finding an item by value

If the first item matches, we check just one item, which takes `O(1)` work. If the only match is at the end or there is no match, we check all `n` items, which takes `O(n)` work. If the first match is equally likely to be at any position, a successful search checks about half the items on average. This also takes `O(n)` work.

### Deleting an item

Deleting the last item takes `O(1)` work because nothing has to move. Deleting the first item moves every remaining item and takes `O(n)` work. If all positions are equally likely, we move about half the items on average. This is still `O(n)` work.

## Glossary

### Contiguous memory

Memory locations that sit next to one another without any gaps. Also called contiguous storage or consecutive memory locations.

### Array

A data structure that reserves a fixed block of memory for a given number of items.

The array we use in this chapter is also called a fixed-size array or a fixed-length array. Its number of slots stays the same.

### List

A data structure that stores items in order. Also called a sequence. Each item has a position in the list. The values need not be sorted.

### Array list

A list implemented with an array. It is also called an array-based list. The name is sometimes written as ArrayList.

An array list can use a fixed-capacity array or a dynamic array, also called a resizable array, that can grow as more storage is needed.

### Index

A number that identifies the position of an item. Also called a subscript or position. Indices often start at 0.

### Element

A single item stored in an array or list. Also called an item or entry.

### Size

The number of elements currently stored in a data structure. Also called the element count, item count, or list length.

Size counts elements. The number of bytes they occupy is a separate measurement. The length of the underlying array counts every slot, including unused ones, so it equals the list's capacity.

### Capacity

The maximum number of elements an array can hold. Also called the allocated slot count. For a fixed-capacity list, this is the largest possible size.

## Invariant

### What rule must an array list follow?

An invariant is a rule that must hold before and after each operation. In an array list, the items start at the beginning of the array and leave no gaps. If there are `size` items, only the slots from `0` through `size - 1` belong to the list. Ignore any values left in the slots after them.

### Why is this rule useful?

We can calculate an item's memory address directly from its position in the list and read it in one step.

### How do we keep the rule when inserting an item?

Insert anywhere from the first position through the position just after the last item. To make room in the middle, move the items starting at the insertion position one slot to the right.

### How do we keep the rule when deleting an item?

Move every item after the deleted item one slot to the left to fill the gap.

### What happens if we break the rule?

If there is a gap, the item at index `i` in the list may no longer be in slot `i` of the array. We can no longer calculate the item's address from its list index alone. The size alone can no longer tell us which slots hold valid data.

## Coding plan

### Declaring an array and storing data

- Choose a fixed capacity and declare an array with that many slots.
- Store the initial values in order, starting with the first slot.
- Record the number of items in the list.
- Declare a variable to hold the position of the item we want to read or change.

### Reading or changing an item at a given index

- Check that the index is at least `0` and less than `size`. If the check fails, do nothing.
- Read the value at that index.
- Store the new value at the same index.

### Finding an item by value

- Store the value we want to find in `target`.
- Start at `index = 0`. While `index < size`, compare each item with `target`.
- When the values match, use `break` to leave the loop. The first matching position remains in `index`.
- If the loop finishes without a match, `index` equals `size`.

### Deleting an item at a given index

- Check that the index is at least `0` and less than `size`. If the check fails, do nothing.
- Move every item after that index one slot to the left.
- Decrease `size` by one.

Start with the item immediately to the right of the gap and work toward the end. If we started at the rightmost item, we would overwrite the next value we need to move.

### Inserting an item at a given index

- Check that the array has room and that the insertion index is between `0` and `size`, inclusive. If either check fails, do nothing.
- Move each item from the insertion index onward one slot to the right.
- Store the new item in the slot that opens up.
- Increase `size` by one.

Start with the rightmost item and work back toward the insertion index. If we started at the insertion index, we would overwrite the next value we need to move.

## New C syntax explained

### `[capacity]` (declaring an array)

To declare an array in C, put square brackets `[]` after the variable name. Write the maximum number of items inside the brackets. For example, `int array[6];` reserves six consecutive slots for integers. The number of slots is fixed, so we choose the capacity when we declare the array.

### `= {...}` (initializing an array)

To give the array initial values, write `= {value0, value1, value2, ...}` before the semicolon. The values fill the slots in order, starting at index `0`. If the initializer has fewer values than the array has slots, C fills the remaining integer slots with zeros. For example, `int array[6] = {100, 200, 300, 400, 500, 0};` stores 100, 200, 300, 400, 500, and 0 in the six slots.

### `[index]` (accessing an item)

After declaring an array, use square brackets to read or change an item. Put its index inside the brackets. C counts from `0`, so `array[0]` accesses the first item and `array[1]` accesses the second.

## C code

### Declaring an array and storing data

```c
/* Declare the array and store the initial values */
int array[6] = {100, 200, 300, 400, 500, 0};
int array_capacity = 6;

/* Set the number of items */
int size = 5;

/* Declare the position variable */
int pos;
```

### Reading or changing an item at a given index

```c
pos = 1;

/* Check the index against the number of items */
if (pos >= 0 && pos < size) {

        /* Read the value */
        int data = array[pos];

        /* Change the value */
        array[pos] = 150;
}
```

### Finding an item by value

```c
/* Choose the value to find */
int target = 300;

/* Declare a variable for the result */
int index;

for (index = 0; index < size; index = index + 1) {
        if (array[index] == target) {
                break;
        }
}
```

### Deleting an item at a given index

```c
pos = 1;

/* Check the index against the number of items */
if (pos >= 0 && pos < size) {

        /* Shift the items to the left */
        for (int i = pos + 1; i < size; i = i + 1) {
                array[i - 1] = array[i];
        }

        /* Decrease the number of items */
        size = size - 1;
}
```

### Inserting an item at a given index

```c
pos = 1;

/* Check the index, size, and capacity */
if (pos >= 0 && pos <= size && size < array_capacity) {

        /* Shift the items to the right */
        for (int i = size - 1; i >= pos; i = i - 1) {
                array[i + 1] = array[i];
        }

        /* Store the new item */
        array[pos] = 250;

        /* Increase the number of items */
        size = size + 1;
}
```
