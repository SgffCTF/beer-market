FROM ubuntu:24.04@sha256:a2d43bffc46670d7108bb3c0468c67c5557c4c92e83e1e34cbff1322ad1b94dc

RUN apt update && apt install socat adduser patchelf -y

WORKDIR /app
COPY ./app/beer_market ./main
COPY ./app/flag.txt ./flag.txt

# run as non-root
RUN adduser user
RUN chown user:user main
RUN chown 500 main
RUN chown 500 flag.txt
USER user

CMD ["socat", "tcp-l:9103,fork,reuseaddr", "EXEC:'/app/main'"]

EXPOSE 9103/tcp
