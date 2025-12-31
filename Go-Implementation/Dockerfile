FROM golang:1.25-alpine AS builder

WORKDIR /app
COPY go.mod ./
# COPY go.sum ./ # If it existed
RUN go mod download

COPY . .
RUN go build -o mapreduce main.go

# Final stage
FROM alpine:latest
WORKDIR /app
COPY --from=builder /app/mapreduce .
# Copy sample inputs or plugins if needed
# COPY plugins/ ./plugins/

ENTRYPOINT ["./mapreduce"]
