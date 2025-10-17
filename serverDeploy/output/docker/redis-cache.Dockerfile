# Auto-generated Dockerfile for redis-cache
FROM redis:6.2

# Resource limits
# Memory: 1.0GB
# CPU: 0.5 cores

EXPOSE 6379

CMD ["start.sh"]
