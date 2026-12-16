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
