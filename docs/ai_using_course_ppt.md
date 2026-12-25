# Teaching Data Structures with a Web Textbook and the Ajou LLM Chatbot

**Chaebin Kim**  
Data Security and Utilization Project Team, Ajou University

---

## 2. Outline

1. [Course overview](#3-the-data-structures-course)
2. [Textbook](#6-illustrations-and-animations-in-the-web-textbook)
3. [Teaching methods](#11-using-an-ai-teaching-assistant-app)
4. [Feedback](#16-from-scanning-answers-to-posting-feedback)
5. [Reflections](#19-what-students-valued-about-using-ai)

<p>
  <img src="ajou-data-structures-media/codex.png" width="124" alt="Codex">
  <img src="ajou-data-structures-media/claude.png" width="132" alt="Claude">
  <img src="ajou-data-structures-media/baze.png" width="102" alt="BAZE">
  <img src="ajou-data-structures-media/gemini.png" width="132" alt="Gemini">
</p>

---

## 3. The Data Structures course

- The course is designed for first-year students.
- They learn how to store data.
- Lecture videos are available on MOCA.
- I focused on three improvements over the previous year’s course — teaching materials, instruction, and feedback.

---

## 4. What I learned from other instructors

| Area | Teaching practice | Example |
| --- | --- | --- |
| Materials | Explain concepts with diagrams | Data Structures, 2024 |
| Materials | Show changes through animation | Data Structures, 2022 |
| Teaching | Adapt instruction to students’ needs | Introduction to Artificial Intelligence, 2025 |
| Feedback | Explain every question | Programming, 2016 |

I used AI to put these ideas into practice in Data Structures.

---

## 5. How I changed the course

- **Materials.** I published the textbook online and added more illustrations and animations.
- **Teaching.** Students could use AI chat to get answers tailored to their questions.
- **Feedback.** I used AI to generate feedback on students’ work.

---

## 6. Illustrations and animations in the web textbook

Last year’s course materials relied mainly on text and code. Students spent considerable effort drawing each change to a data structure or picturing it in their heads. There was too little time in class to show every animation.

In the web textbook, I kept the written explanations brief and used animations for examples and additional detail.

---

## 7. Array demonstration

[![An array with five stored values and one unused slot. The first value is about to increase by one.](ajou-data-structures-media/array-preview.png)](ajou-data-structures-media/array.mov)

[Watch the array demonstration · 7 seconds · MOV](ajou-data-structures-media/array.mov)

**Why keep data together?** When every item needs the same operation, keeping the items together makes it easy to process them in order. Reserve enough slots in advance and fill them from left to right, leaving no gaps.

**Add 1 to every item.** The animation visits the five stored values in turn. The sixth slot is unused.

| Array state | Index 0 | Index 1 | Index 2 | Index 3 | Index 4 | Index 5 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Before | 100 | 200 | 300 | 400 | 500 | 0 (unused) |
| After | 101 | 201 | 301 | 401 | 501 | 0 (unused) |

---

## 8. Splitting a leaf in a 2–3 tree

> The rightmost leaf temporarily holds the keys 1, 2, and 3. Which key moves up when the leaf splits?

[![A 2–3 tree with keys 1, 2, and 3 in the same leaf just before it splits.](ajou-data-structures-media/tree-preview.png)](ajou-data-structures-media/tree-split.mp4)

[Watch the clip from the slide · 4 seconds](ajou-data-structures-media/tree-split.mp4) · [Watch the full insertion sequence · 49 seconds](ajou-data-structures-media/tree.mov)

The middle key, **2**, becomes the new root. The left child holds 1 and the right child holds 3. The minimum, 1, is still in the leftmost leaf, now one level farther from the root.

---

## 9. How I built the web textbook

80 lines of code → code walkthroughs → explanations of key concepts → web textbook chapters → animations

| Contributor | Task |
| --- | --- |
| <img src="ajou-data-structures-media/instructor.png" width="21" alt=""> Instructor | Wrote the code and explanations |
| <img src="ajou-data-structures-media/claude.png" width="84" alt="Claude"> | Checked for logical errors |
| <img src="ajou-data-structures-media/gemini.png" width="84" alt="Gemini"> | Reviewed the material from a learner’s perspective |
| <img src="ajou-data-structures-media/codex.png" width="84" alt="Codex"> | Translated between Korean and English and built the website |
| <img src="ajou-data-structures-media/instructor.png" width="21" alt=""> Instructor | Reviewed the final content |

---

## 10. The web textbook in numbers

- I created **379 visuals across 14 chapters**.
- The site recorded **1,200 visits and 16,000 clicks**, including activity during testing.
- I’m still revising the textbook.

---

## 11. Using an AI teaching assistant app

Students could chat with an AI teaching assistant about the course materials. The release schedule and installation process made it difficult to get the app to students. I’m adding voice chat, animations, and a way to access the tutor through Zoom.

### Data Structures Chat demonstration

<a href="ajou-data-structures-media/ai-tutor.mp4"><img src="ajou-data-structures-media/ai-tutor-preview.png" width="265" alt="The AI Tutor and Class Chats tabs in the Data Structures Chat app."></a>

[Watch the app demonstration · 48 seconds](ajou-data-structures-media/ai-tutor.mp4) · The recording shortens the wait for responses.

1. **Check a concept.** The user asks the AI tutor what parent and child nodes are in a tree.
2. **Review feedback.** The app lists class chats for days 1–5. The user opens the day 3 discussion on parent and child nodes to review an answer and the tutor’s feedback.
3. **Ask a follow-up question.** The tutor explains that a node can have several children, while each node except the root has exactly one parent. The user asks, “Why does the root have no parent?” The tutor explains that the root is the starting point of the tree.

---

## 12. Connecting the Ajou LLM chatbot to Ajou Bb

I uploaded the course materials to the Ajou LLM chatbot and linked to it from Ajou Blackboard (Ajou Bb).

![The Data Structures AI Tutor link and final exam review instructions on Ajou Bb.](ajou-data-structures-media/ajou-bb-tutor.png)

**Data Structures AI Tutor (Ajou LLM)**

> Use this AI tutor to review for the Data Structures final. Work through the mini-quizzes from sessions 15–28 to connect concepts to C code. Use the past exam questions and review quizzes from session 29 to identify any steps you still find confusing. You can use the tutor without signing in to Ajou LLM separately.

---

## 13. A question for the chatbot

**Question**

> What are the advantages of keeping the data together at one end of the array?

**Ajou LLM**

> If you store the items at the front of the array without gaps, each item’s position in the list matches its array index. You can read item *i* directly. The number of stored items also tells you the index of the next free slot. Appending an item takes just one assignment, so it takes O(1) time. Heaps also …

*The screenshot ends here.*

![The original question and the visible part of the Ajou LLM response in Korean.](ajou-data-structures-media/tutor-chat.png)

---

## 14. Ajou LLM chatbot usage

| Reporting point | Credits used |
| --- | ---: |
| After the November launch | 6,000 |
| As of December | 10,000 |

---

## 15. Adjusting the workload based on student surveys

In every class, I asked students how much material they felt we had covered. I analyzed the survey responses to see how the perceived workload varied with the topics we studied.

I used those patterns to estimate how demanding each week’s planned topics would be and adjust how much material to cover.

---

## 16. From scanning answers to posting feedback

### Quizzes

1. I scanned the submissions and used Codex to convert the scans to image files.
2. I used optical character recognition (OCR) to extract the text and checked the results.
3. I generated and reviewed the feedback.
4. I posted the feedback on Ajou Bb and updated the attendance records.

### Midterm exam

I developed a rubric from the previous year’s grading results. I used OCR to extract the text from the scanned midterm answers, graded the responses, and generated feedback.

---

## 17. Sample midterm feedback on lists and stacks

**Ajou University · Data Structures · Fictional example for demonstration**

| Section score | Overall score |
| ---: | ---: |
| 33 / 35 | 93 / 100 |

You explained how stack operations relate to time complexity. Now describe, step by step, which way the values move in the array and in what order you pop operators from the stack.

### Question 1-1. Lists · 5 / 5

**Sample answer**

> A list is an ordered collection of values. An array implementation stores those values in consecutive slots in the same order.

### Question 1-2. Insertion and deletion in the middle · 4 / 5

**Sample answer**

> To insert a value, start with the last item and shift each item one slot to the right. Put the new value in the empty slot. To delete a value, remove the item you want to delete.

**Why you received this score**

You correctly explained that insertion starts by shifting items from the end. I deducted one point because you left out how to close the gap after deletion. Shift each following item one slot to the left.

![Original Korean feedback sheet for the fictional midterm example.](ajou-data-structures-media/midterm-feedback.png)

---

## 18. Quiz and exam feedback in numbers

| Assessment | Progress |
| --- | --- |
| 26 quizzes | OCR captured 8,523 individual answers across 1,021 submissions. I generated feedback on those answers. |
| Midterm exam | I used OCR to read 920 individual answers and generated feedback. |
| Final exam | Grading is in progress. |

---

## 19. What students valued about using AI

| Survey item | Mean score out of 5 |
| --- | ---: |
| Using AI for independent study | 4.3 |
| Recommending the use of AI in other courses | 4.3 |
| Willingness to take another course that uses AI | 4.3 |
| Greater interest in the subject through AI use | 4.3 |

---

## 20. Where the course could improve

| Survey item | Mean score out of 5 | Teaching notes |
| --- | ---: | --- |
| Completing assignments that use AI | 3.9 | I encouraged students to solve problems independently. |
| Greater participation in class and improved AI skills | 3.9 | One idea is to have students survey the views of practitioners and public figures. |
| Guidance on how to use AI | 3.7 | I’m exploring ways students can use AI to learn. |

---

## 21. A request for university-wide guidance

I would like the university to provide guidelines on how students can use AI across courses. Instructors could adapt them to their own classes. Even a basic set of shared guidelines would make it much easier to get started.

---

## 22. Lessons from teaching with AI

- AI helped me prepare teaching materials and write feedback more efficiently.
- I can still streamline parts of that process.
- I had more material to read and review.
- We need more creative ways to use AI in teaching.
- We need a standard lesson plan for teaching students how to use AI.

---

## 23. Acknowledgments — teaching seminars and workshops

| Lecture, workshop, or consultation | How I applied it |
| --- | --- |
| Teaching with AI | Developed rubrics for the midterm and final exams |
| Designing courses with AI | Prepared teaching materials |
| AI × Ajou Bb | Developed feedback for quizzes, the midterm, and the final |
| Course design with Claude Code | Developed the course plan |
| Teaching consultation | Reviewed the course as a whole and identified improvements |

---

## 24. Thank you
