--- 1. Все книги (простой SELECT)
SELECT * FROM books;

--- 2. Книги с авторами (JOIN)
SELECT b.title, a.last_name, b.publish_year FROM books b JOIN authors a ON b.author_id = a.author_id;

--- 3. Книги в наличии (WHERE)
SELECT title, copies_available FROM books WHERE copies_available > 0;

--- 4. Сколько книг в каждом жанре (GROUP BY + COUNT)
SELECT g.genre_name, COUNT(b.book_id) as book_count FROM genres g JOIN books b ON g.genre_id = b.genre_id GROUP BY g.genre_name;

--- 5. Жанры, где больше 1 книги (HAVING)
SELECT g.genre_name, COUNT(b.book_id) as book_count FROM genres g JOIN books b ON g.genre_id = b.genre_id GROUP BY g.genre_name HAVING COUNT(b.book_id) > 1;

--- 6. Кто взял книгу 'Война и мир' (Сложный JOIN)
SELECT r.first_name, r.last_name, l.loan_date FROM loans l JOIN readers r ON l.reader_id = r.reader_id JOIN books b ON l.book_id = b.book_id WHERE b.title = 'Война и мир';

--- 7. Книги, которые сейчас на руках
SELECT b.title, r.last_name FROM loans l JOIN books b ON l.book_id = b.book_id JOIN readers r ON l.reader_id = r.reader_id WHERE l.is_returned = FALSE;

--- 8. Сколько раз брали каждую книгу
SELECT b.title, COUNT(l.loan_id) as times_taken FROM books b LEFT JOIN loans l ON b.book_id = l.book_id GROUP BY b.title ORDER BY times_taken DESC;

--- 9. Все авторы, даже те, чьих книг нет (LEFT JOIN)
SELECT a.last_name, b.title FROM authors a LEFT JOIN books b ON a.author_id = b.author_id;

--- 10. Читатели, которые брали более 1 книги (Подзапрос)
SELECT first_name, last_name FROM readers WHERE reader_id IN (SELECT reader_id FROM loans GROUP BY reader_id HAVING COUNT(loan_id) > 1);

--- 5 таблиц
SELECT * FROM authors;
---
SELECT * FROM genres;
---
SELECT * FROM books;
---
SELECT * FROM readers;
---
SELECT * FROM loans;
