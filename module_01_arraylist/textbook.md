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
