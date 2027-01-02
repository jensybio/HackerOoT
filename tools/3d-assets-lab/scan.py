"""Resumable, single-worker compatibility checks using the viewer's conversion gates."""
import argparse
from collections import Counter
import json
import re
import sys
import time

from lab import OUTPUT, REPO, python_path
from extractor.library import discover
from extractor.targets import targets
from viewer_backend import BuildCache, ModelCaches, split_warnings


def select_models(index, args):
    for model in index["models"]:
        if args.kind and model["kind"] != args.kind:
            continue
        if args.category and model["category"].casefold() != args.category.casefold():
            continue
        if args.match.casefold() not in " ".join((model["name"], model["key"], model.get("alias", ""))).casefold():
            continue
        yield model


def summary(rows):
    rows = list(rows)
    return dict(backend_warnings=sum(bool(r.get("backend_warning")) for r in rows),
                status=dict(Counter(r["status"] for r in rows)),
                failures=dict(Counter(r["stage"] for r in rows if r["status"] == "failed")))


def save(path, records, models):
    rows = [records[m["key"]] for m in models]
    report = dict(version=1, selected=summary(rows), total=summary(records.values()), models=records)
    temp = path.with_suffix(".tmp")
    temp.write_text(json.dumps(report, indent=2, ensure_ascii=False), encoding="utf-8")
    temp.replace(path)


def inspect_model(cache, job):
    started = time.monotonic()
    built = cache.request()
    if built:
        cache.thread.join()
    state = cache.status()
    info = state["current"]
    if state["error"] or not info or state["stale"]:
        raise RuntimeError(state["error"] or "No current preview")
    metrics = info["glb_metrics"]
    return dict(status="warning" if info.get("warning") else "passed", warning=info.get("warning"),
                backend_warning=info.get("backend_warning"),
                masked_materials=len(metrics.get("alpha_masks", [])),
                flipbooks=info.get("preview_materials", {}).get("flipbook_count"),
                fingerprint=info["fingerprint"], generation=info["generation"], cached=not built,
                seconds=round(time.monotonic()-started, 3), timings=info["timings"],
                candidates=len(job["clips"]), bones=info["source_metrics"]["bones"],
                **{k: metrics[k] for k in ("triangles", "images", "textured_primitives", "animations")})


def scan(models, caches, path, limit, retry=False):
    records = {}
    if path.exists():
        previous = json.loads(path.read_text(encoding="utf-8"))
        if previous.get("version") != 1:
            raise ValueError("Unknown scan report version")
        records = previous["models"]
        for record in records.values():
            split_warnings(record)
            if record["status"] == "warning" and not record.get("warning") and record.get("backend_warning"):
                record["status"] = "passed"
    queue = []
    for m in models:
        key = m["key"]
        old = records.get(key, {})
        row = dict(name=m["name"], category=m["category"], kind=m["kind"])
        records[key] = row
        if key not in caches.jobs:
            row.update(status="blocked", reason=m.get("blocked", "No preview job"))
            continue
        try:
            cache = caches.get(key)
            fingerprint = cache.key()
        except (ValueError, OSError) as exc:
            row.update(status="failed", stage="source", error=str(exc))
            continue
        if old.get("fingerprint") == fingerprint:
            if old.get("status") == "failed" and not retry:
                records[key] = {**old, **row}
                continue
            current = cache.current
            if (old.get("status") in ("passed", "warning") and current
                    and current.get("generation") == old.get("generation")
                    and current.get("fingerprint") == fingerprint):
                records[key] = {**old, **row}
                continue
        row.update(status="pending", fingerprint=fingerprint)
        queue.append(key)
    save(path, records, models)
    print(f"{len(models)} selected, {len(queue)} pending. Report: {path}", flush=True)
    for i, key in enumerate(queue[:limit], 1):
        row = records[key]
        print(f"[{i}/{min(limit,len(queue))}] {key}", flush=True)
        try:
            row.update(inspect_model(caches.get(key), caches.jobs[key]))
        except Exception as exc:
            # One failed conversion must not stop unrelated jobs. Keep the original log path.
            stage = re.search(r"Conversion failed at (\w+)", str(exc))
            row.update(status="failed", stage=stage[1] if stage else "conversion", error=str(exc))
        save(path, records, models)
        print("  "+row["status"], row.get("stage", ""), flush=True)
    result = summary([records[m["key"]] for m in models])
    print(json.dumps(result, indent=2))
    return int(bool(result["failures"]))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    group = parser.add_mutually_exclusive_group()
    group.add_argument("--skeletal", dest="kind", action="store_const", const="Skeleton")
    group.add_argument("--static", dest="kind", action="store_const", const="Display list")
    parser.add_argument("--category", help="Exact library category, e.g. NPCs")
    parser.add_argument("--match", default="", help="Part of a model name, package or symbol")
    parser.add_argument("--limit", type=int, default=10, help="Maximum new checks per run (default 10)")
    parser.add_argument("--retry", action="store_true", help="Include previous failures")
    parser.add_argument("--plan", action="store_true", help="Count candidates only, without Blender")
    args = parser.parse_args()
    if args.limit < 1:
        parser.error("--limit must be positive")
    index = discover(REPO)
    models = list(select_models(index, args))
    if not models:
        parser.error("No matching models. Check filters and extracted assets.")
    if args.plan:
        jobs = targets(index)
        print(json.dumps(Counter("eligible" if m["key"] in jobs else m.get("blocked", "blocked")
                                 for m in models), indent=2))
        return 0
    if not python_path().is_file():
        parser.error("Missing Blender backend. Run lab.py setup first.")
    caches = ModelCaches(BuildCache())
    caches.register(index)
    return scan(models, caches, OUTPUT / "compatibility.json", args.limit, args.retry)


if __name__ == "__main__":
    try:
        sys.exit(main())
    except KeyboardInterrupt:
        print("\nStopped. Repeat the command to resume.", file=sys.stderr)
        sys.exit(130)
