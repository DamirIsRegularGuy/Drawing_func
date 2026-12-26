CC = g++ $(CFLAGS)
CFLAGS =

parserTest: Parser.cpp Scanner.cpp Parser.h Scanner.h
	$(CC) -o parserTest -D PARSER_TEST Parser.cpp Scanner.cpp

scannerTest: Scanner.cpp Scanner.h
	$(CC) -o scannerTest -D SCANNER_TEST Scanner.cpp

clean:
	rm -f parserTest scannerTest
