# BLE sensitivity measurements

`run.sh` runs the study and writes `measurements.csv` and an intermediate
`results.csv` in each batch directory. To regenerate the final report faster
from existing text results, use this command.

```sh
python3 showcases/applications/bleStudy/measurements.py --fast RESULTS_DIRECTORY
```

The fast reader uses the `.vci` vector index to locate application samples in
paired, single-run version 3 text results. For a batch with a missing or stale
index or an unsupported layout, it runs Scavetool and writes `results.csv`.
Omit `--fast` to use Scavetool for every batch and regenerate all intermediate
exports.
