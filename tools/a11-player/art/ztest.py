import socket

s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
s.connect("/accounts/devuser/a11art/zygote.sock")
print("CONNECT OK")
s.close()
