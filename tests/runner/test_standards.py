# SPDX-License-Identifier: LGPL-3.0-or-later
"""Challenge requirement links without editing the test or review registers."""
import runpy
import unittest
from pathlib import Path
from unittest.mock import patch

CHECKER = Path(__file__).resolve().parents[1] / "quality/check_standards.py"
matrix = runpy.run_path(str(CHECKER))


class StandardsTest(unittest.TestCase):
    def setUp(self):
        self.claims = {"observed": {"verdict": "supported", "file": "tests/peer.test"},
                       "candidate": {"verdict": "regression", "file": "tests/local.test"}}
        self.hashes = {"tests/peer.test": "a" * 64}
        self.row = dict(catalog="sample", requirement="REQ-1", catalog_locator="2.1",
                        topic="Response", examples="observed", related="candidate",
                        scope="example", basis="Receive a response",
                        evidence_sha256=matrix["evidence"](["observed"], self.claims, self.hashes))
        self.old = {"REQ-1": self.row}
        self.validate([self.row])

    def validate(self, rows):
        matrix["validate"](rows, self.claims, self.hashes, self.old)

    def test_bad_rows(self):
        for changes in ({"examples": "absent"}, {"related": "absent"}, {"related": "observed"},
                        {"examples": "candidate", "related": ""}, {"examples": "observed observed"},
                        {"catalog": "other"}, {"catalog_locator": ""}, {"scope": "partial"},
                        {"examples": "", "evidence_sha256": ""}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                self.validate([self.row | changes])
        for rows in ([], [self.row, self.row]):
            with self.assertRaises(ValueError):
                self.validate(rows)

    def test_stale_review_and_verdict(self):
        with patch.dict(self.hashes, {"tests/peer.test": "b" * 64}):
            with self.assertRaisesRegex(ValueError, "Stale evidence"):
                self.validate([self.row])
        self.claims["observed"]["verdict"] = "regression"
        with self.assertRaisesRegex(ValueError, "not a supported"):
            self.validate([self.row])

    def test_removing_one_of_two_direct_claims(self):
        self.old = {"REQ-1": self.row | {"examples": "observed earlier"}}
        for basis in ("No reason", "Retired observed because another test covers it.",
                      "Retired earlier because "):
            with self.subTest(basis=basis), self.assertRaisesRegex(ValueError, "lost direct example earlier"):
                self.validate([self.row | {"basis": basis}])
        self.validate([self.row | {"basis": "Still observed. Retired earlier because its input was invalid."}])

    def test_related_claim_remains_a_gap(self):
        gap = self.row | {"scope": "partial", "examples": " ", "evidence_sha256": ""}
        with self.assertRaisesRegex(ValueError, "lost direct example observed"):
            self.validate([gap])
        gap["basis"] = "Retired observed because the probe checks only local state."
        self.validate([gap])
        text = matrix["render"]([gap], self.claims, self.old, [("01", 1, 1)])
        self.assertIn("0 of 1 catalog entries", text)
        self.assertIn("**Lost since the last snapshot** — REQ-1.", text)
        self.assertNotIn("tests/local.test", text)
