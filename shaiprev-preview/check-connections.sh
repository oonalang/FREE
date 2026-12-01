#!/usr/bin/env bash
set -u
base="https://ethnir.x10.mx"
result=0
for endpoint in get-key.php account.php connect.php; do
  printf '\n%s\n' "$base/$endpoint"
  # No keys, device identifiers, POST requests, cookies, or TLS bypass.
  if status=$(curl --silent --show-error --output /dev/null \
      --connect-timeout 10 --max-time 25 --proto '=https' \
      --write-out 'HTTP %{http_code} | TLS verification %{ssl_verify_result} | connect %{time_connect}s | total %{time_total}s\n' \
      "$base/$endpoint"); then
    printf '%s\n' "$status"
    case "$status" in
      "HTTP 5"*|"HTTP 000"*) result=1 ;;
    esac
  else
    result=1
  fi
done
printf '\nReachability only. HTTP 4xx/redirects can be intentional. Signed login, key validity and device binding require an authorized client test.\n'
exit "$result"
