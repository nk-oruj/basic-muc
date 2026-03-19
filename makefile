build:
	gcc -o main source/main.c source/socket.c source/command.c -Iincludes

deploy:
	ssh phetour "rm -rf ~/basic-muc/*" && scp -r ./* phetour:~/basic-muc/