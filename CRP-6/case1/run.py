from pathlib import Path
import sys

project_directory = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(project_directory))
from trimuse.main import main

if __name__ == "__main__":
    main(Path(__file__).with_name("case.xml"))
