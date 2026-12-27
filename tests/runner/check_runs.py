# SPDX-License-Identifier: LGPL-3.0-or-later
"""Check run selection and completion after opp_test matches aggregate output."""

import re
import sys
from pathlib import Path

START = re.compile(r"Preparing for running configuration .*?, run #(\d+)\.")
VERDICT = re.compile(r"PROTOCOLTEST .*: (?:PASS|FAIL)")


def check(fixture, output, errors):
    source = fixture.read_text()
    args = re.search(r"^%extraargs:[ \t]*(.*)$", source, re.MULTILINE)
    protocol = re.findall(r"^PROTOCOLTEST .*: PASS$", source, re.MULTILINE)
    if not args and not protocol:
        return
    first = last = 0
    if args:
        selection = re.fullmatch(r"-r (\d+)\.\.(\d+)", args[1].strip())
        if not selection:
            raise ValueError(f"unsupported run selection {args[1]!r}")
        first, last = map(int, selection.groups())
    size = last - first + 1
    markers = protocol or re.findall(r"^%contains: stdout\n(.+)$", source, re.MULTILINE)
    negative = re.search(r"^%exitcode: 1$", source, re.MULTILINE)
    # The route-over probe must actually queue traffic in each run.
    check_queue = fixture.name == "LowpanQueuedRouteOver.test"
    queued = set()
    if check_queue:
        markers.remove("POSTROUTING -> QUEUE")
    # Both endpoint applications print their own completion line.
    copies = 2 if fixture.name == "Ieee802154NativeGate_1.test" else 1
    if size < 1 or (not negative and len(markers) not in (1, size)):
        raise ValueError("expected one completion marker or one per selected run")

    observed = []
    with output.open(errors="replace") as stream:
        for line in stream:
            start = START.match(line)
            if start:
                number = int(start[1])
                if number != first + len(observed) or number > last:
                    raise ValueError(f"unexpected run #{number}")
                observed.append(0)
                continue
            if check_queue and observed and "POSTROUTING -> QUEUE" in line:
                queued.add(number)
            message = line.rstrip("\r\n")
            if message in markers or VERDICT.fullmatch(message):
                if negative:
                    raise ValueError(
                        f"unexpected success or protocol marker: {message}"
                    )
                if not observed:
                    raise ValueError(f"marker before run start: {message}")
                wanted = markers[0 if len(markers) == 1 else len(observed) - 1]
                if message != wanted:
                    raise ValueError(f"unexpected marker in run #{number}: {message}")
                observed[-1] += 1

    if len(observed) != size:
        raise ValueError(f"expected {size} runs, observed {len(observed)}")
    if negative:
        # Cmdenv writes run numbers and errors to separate streams.
        expected = re.findall(r"^%contains: stderr\n(.+)$", source, re.MULTILINE)
        diagnostics = [
            s for s in errors.read_text().splitlines() if s.startswith("<!> Error:")
        ]
        if (
            len(expected) != 1
            or len(diagnostics) != size
            or any(expected[0] not in s for s in diagnostics)
        ):
            raise ValueError(f"expected {size} matching initialization errors")
    else:
        for run, count in enumerate(observed, first):
            if check_queue and run not in queued:
                raise ValueError(f"run #{run} has no post-routing queue trace")
            if count != copies:
                raise ValueError(
                    f"run #{run} expected {copies} completion markers, observed {count}"
                )


if __name__ == "__main__":
    try:
        check(*map(Path, sys.argv[1:]))
    except (OSError, ValueError) as error:
        sys.exit(f"{sys.argv[1]}: {error}")
