#!/usr/bin/env bash
# Run from any directory. Build ./computor with make before running this script.
# Override the per-equation limit with: TIMEOUT_SECONDS=5 bash tests/run_tests.sh
set -u
set -o pipefail

script_dir=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd) || exit 1
program="$script_dir/../computor"
input="$script_dir/test.txt"
output="$script_dir/outfile"
seconds=${TIMEOUT_SECONDS:-2}

if [[ ! $seconds =~ ^[1-9][0-9]*$ ]]; then
    printf 'TIMEOUT_SECONDS must be a positive integer.\n' >&2
    exit 2
fi
if [[ ! -x $program ]]; then
    printf 'Executable missing: %s\nRun make in the project directory first.\n' "$program" >&2
    exit 2
fi
if [[ ! -r $input ]]; then
    printf 'Cannot read %s\n' "$input" >&2
    exit 2
fi
for dependency in timeout sed; do
    if ! command -v "$dependency" >/dev/null 2>&1; then
        printf 'Required command missing: %s\n' "$dependency" >&2
        exit 2
    fi
done

count=0
normal=0
nonzero=0
timed_out=0

{
    printf 'COMPUTOR OUTPUT REVIEW\n'
    printf 'Program: %s\nInput: %s\nTimeout per equation: %ss\n' "$program" "$input" "$seconds"
    printf 'Exit status 0 means the program finished, not that its answer is correct.\n'

    while IFS= read -r equation || [[ -n $equation ]]; do
        ((count += 1))
        printf '\n========== CASE %03d ==========\n' "$count"
        printf 'Equation: %s\nOutput:\n' "$equation"

        # Quote the equation as ONE argument. Capture both output streams and
        # remove ANSI colors for a readable report. Close stdin so the program
        # cannot consume the remaining test equations.
        timeout --kill-after=1s "${seconds}s" "$program" "$equation" </dev/null 2>&1 |
            sed -E $'s/\033\\[[0-9;]*m//g'
        statuses=("${PIPESTATUS[@]}")
        status=${statuses[0]}
        if (( statuses[1] != 0 )); then
            printf 'Report filtering failed.\n' >&2
            exit 2
        fi
        printf '\nExit status: %d\n' "$status"

        if (( status == 124 || status == 137 )); then
            ((timed_out += 1))
            printf 'Result: TIMEOUT or forced kill; inspect this case.\n'
        elif (( status == 0 )); then
            ((normal += 1))
            printf 'Result: FINISHED (answer needs review).\n'
        else
            ((nonzero += 1))
            printf 'Result: NONZERO EXIT (error or crash).\n'
        fi
    done < "$input"

    printf '\n========== SUMMARY ==========\n'
    printf 'Total: %d\nFinished with status 0: %d\nNonzero exits: %d\nTimeouts/forced kills: %d\n' \
        "$count" "$normal" "$nonzero" "$timed_out"
} > "$output" || exit 2

printf 'Recorded %d equations in %s\n' "$count" "$output"
printf 'Finished: %d | Nonzero exits: %d | Timeouts/forced kills: %d\n' "$normal" "$nonzero" "$timed_out"
if (( nonzero > 0 || timed_out > 0 )); then
    exit 1
fi
