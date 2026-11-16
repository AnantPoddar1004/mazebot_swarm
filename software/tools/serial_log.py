#!/usr/bin/env python3
"""Display board serial output and save timestamped lines locally."""

import argparse
from datetime import datetime
from pathlib import Path
import sys


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--port', required=True)
    parser.add_argument('--baud', type=int, default=38400)
    parser.add_argument('--role', choices=['swarm-controller', 'mazebot-0', 'mazebot-1', 'mazebot-2'],
                        default='swarm-controller')
    args = parser.parse_args()
    try:
        import serial
    except ImportError:
        parser.exit(1, 'Install pyserial in your Python environment to capture logs.\n')

    log_dir = Path(__file__).resolve().parents[2] / 'logs'
    try:
        with serial.Serial(args.port, args.baud, timeout=1) as board:
            log_dir.mkdir(exist_ok=True)
            stamp = datetime.now().astimezone().strftime('%Y%m%d-%H%M%S-%f')
            path = log_dir / f'{args.role}-{stamp}.log'
            with path.open('x', encoding='utf-8', buffering=1) as output:
                output.write(f'# role={args.role} port={args.port} baud={args.baud}\n')
                print(f'Saving to {path}; Ctrl-C to stop.', flush=True)
                while True:
                    data = board.readline()
                    if not data:
                        continue
                    timestamp = datetime.now().astimezone().isoformat(timespec='milliseconds')
                    message = data.decode('utf-8', errors='replace').rstrip('\r\n')
                    line = f'{timestamp} [{args.role}] {message}'
                    print(line, flush=True)
                    output.write(line + '\n')
    except KeyboardInterrupt:
        print('\nLog capture stopped.')
    except (serial.SerialException, OSError) as exc:
        print(f'Log capture failed: {exc}', file=sys.stderr)
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
