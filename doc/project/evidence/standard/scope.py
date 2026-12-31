# SPDX-License-Identifier: LGPL-3.0-or-later
"""Account for every pinned edition, including those outside the register."""

from statements import CONFORMANCE, HERE, ROOT, records


def scope_view(groups, outputs):
    # Both decision tables identify editions by basename, without a family.
    folders = {}
    for path in sorted(HERE.glob("*/*/sources.csv")):
        name = path.parent.name
        if name in folders:
            raise ValueError(f"Ambiguous edition in scope decisions: {name}")
        folders[name] = path.parent

    decisions = {}
    campaign = CONFORMANCE / "campaigns/assessment-61/editions.csv"
    for path in (campaign, HERE / "scope.csv"):
        for name, action, profile, reason in records(path, "edition disposition scope decision"):
            if name not in folders or name in decisions:
                raise ValueError(f"{path}: unknown or duplicate edition {name}")
            if action not in {"add", "update", "conditional", "dependency", "excluded", "historical"}:
                raise ValueError(f"{path}: unknown disposition for {name}")
            decisions[name] = (action, profile, reason)

    # Keep the campaign decisions intact. A profile can later activate a
    # conditional edition without changing the historical assessment.
    pending = {name for name, (action, _, _) in decisions.items()
               if action == "conditional" or (action == "excluded" and name.startswith("rfc"))}
    profiles = {}
    for name, state, source, marker, reason in records(HERE / "profiles.csv", "edition state source marker reason"):
        if name not in pending:
            raise ValueError(f"{name}: unexpected or repeated profile assessment")
        pending.remove(name)
        allowed = {"excluded"} if decisions[name][0] == "excluded" else {"active", "inactive"}
        if state not in allowed:
            raise ValueError(f"{name}: invalid profile state {state}")
        target = (ROOT / source).resolve()
        if (not target.is_relative_to(ROOT / "src/miot") or not target.is_file()
                or marker not in target.read_text(encoding="utf-8")):
            raise ValueError(f"{name}: stale profile reference in {source}")
        if state == "active" and not (folders[name] / "statements.csv").is_file():
            raise ValueError(f"{name}: active profile requires inspected statements")
        profiles[name] = f"**{state.capitalize()}** · {reason} [{target.name}](../../../../{source})"
    if pending:
        raise ValueError(f"Missing profile assessments: {sorted(pending)}")

    lines = ["# Scope by edition", "",
             f"Each of the {len(folders)} editions links to its source pins. "
             "Follow the topic count to see what the register covers or the inspection link "
             "to see which statements were compared with the implementation. "
             "A dash means that kind of evidence is absent.", "",
             "The [assessment decisions](../conformance/campaigns/assessment-61/editions.csv) "
             "record why an edition was added, updated, limited to a dependency or condition, "
             "or excluded. The [supplement](scope.csv) covers the "
             "[IEEE family](../protocol/ieee802154/standards.md#family). "
             "For editions without a separate decision, the register groups define the scope. "
             "See [profile status](../conformance/status.md) for verdicts.", "",
             "The [profile checks](profiles.csv) revisit conditional and excluded RFCs. "
             "Active means a selected path or input exercises part of the edition. "
             "Inactive means the triggering feature was absent from the paths inspected. "
             "Excluded identifies a deliberate profile boundary. "
             "The source markers locate the inspection and cannot prove that a feature is absent everywhere.", "",
             "| Edition | Topics | Inspection | Scope | Decision |",
             "| --- | ---: | --- | --- | --- |"]
    for name, folder in folders.items():
        edition = folder.relative_to(HERE)
        rows = groups.get(folder / "requirements.csv", [])
        topics = f"[{len(rows)}]({edition}/catalog.md)" if rows else "—"
        inspected = (folder / "statements.csv").is_file()
        inspection = "—"
        if name in decisions:
            action, profile, reason = decisions[name]
            if action == "dependency" and not inspected:
                raise ValueError(f"{edition}: dependency requires inspected statements")
            if action in {"add", "update"} and folder / "catalog.md" not in outputs:
                raise ValueError(f"{edition}: {action} decision requires a catalog")
            decision = profiles.get(name, f"**{action.capitalize()}** · {reason}")
        elif rows:
            profile = ", ".join(sorted({row[0] for row in rows}))
            decision = "Registered topics"
        else:
            raise ValueError(f"{edition}: missing scope decision")
        if inspected:
            inspection = f"[Catalog]({edition}/catalog.md) · [Inspect](../conformance/inspection.md#{name})"
        lines.append(f"| [{edition}]({edition}/sources.csv) | {topics} | {inspection} | {profile} | {decision} |")
    return "\n".join(lines) + "\n"
