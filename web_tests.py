"""End-to-end smoke test of the local C++ web server (standard library only)."""

import re
import socket
import subprocess
import sys
import tempfile
import time
import urllib.error
import urllib.parse
import urllib.request
from pathlib import Path


def free_port():
    with socket.socket() as sock:
        sock.bind(("127.0.0.1", 0))
        return sock.getsockname()[1]


def request(base, path, data=None):
    payload = None if data is None else urllib.parse.urlencode(data).encode()
    with urllib.request.urlopen(base + path, payload, timeout=5) as response:
        return response.geturl(), response.read().decode("utf-8")


def start_server(executable, directory, port):
    process = subprocess.Popen(
        [str(executable), "--port", str(port)], cwd=directory,
        stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
    )
    for _ in range(80):
        if process.poll() is not None:
            raise AssertionError("Web server exited before becoming ready")
        try:
            request(f"http://127.0.0.1:{port}", "/")
            return process
        except (urllib.error.URLError, TimeoutError):
            time.sleep(0.1)
    process.terminate()
    raise AssertionError("Web server did not become ready")


def stop_server(process):
    process.terminate()
    try:
        process.wait(timeout=5)
    except subprocess.TimeoutExpired:
        process.kill()
        process.wait(timeout=5)


def main():
    executable = Path(sys.argv[1]).resolve()
    with tempfile.TemporaryDirectory(prefix="campus-web-test-") as temp:
        directory = Path(temp)
        port = free_port()
        base = f"http://127.0.0.1:{port}"
        process = start_server(executable, directory, port)
        try:
            _, home = request(base, "/")
            assert "The campus ledger" in home
            assert "PAF-IAST Lost &amp; Found" in home
            assert "grid-template-columns" in request(base, "/styles.css")[1]
            _, form = request(base, "/new")
            assert "STC - 1st floor" in form and "STC - 2nd floor" in form
            assert "STC - 3rd floor" not in form and "C1 - 5th floor" in form
            assert "A2 - 5th floor" in form and "B2 - 5th floor" in form
            csrf = re.search(r"name='csrf' value='([^']+)'", form).group(1)
            assert len(csrf) >= 32

            report = dict(
                csrf=csrf, type="L", itemName="Casio Calculator",
                category="Electronics", color="Black",
                description="Scientific calculator", location="A1 - 2nd floor",
                locationDetail="Room 204",
                date="2026-12-10", studentName="Alice",
                contact="alice@example.edu",
            )
            url, page = request(base, "/reports", report)
            assert url.endswith("/report/L101?created=1") and "Casio Calculator" in page
            assert "A1 - 2nd floor - Room 204" in page
            report.update(type="F", date="2026-12-11", studentName="Bob")
            url, page = request(base, "/reports", report)
            assert url.endswith("/report/F101?created=1")
            assert "<strong>100</strong><small>/ 100</small>" in page and "L101" in page
            assert "F101" in request(base, "/?q=casio&type=F")[1]
            assert "Delete this report?" in request(base, "/report/F101/delete")[1]

            try:
                request(base, "/reports", {**report, "csrf": "invalid"})
                raise AssertionError("CSRF protection failed")
            except urllib.error.HTTPError as error:
                assert error.code == 403
            try:
                request(base, "/reports", {**report, "date": "2026-02-30"})
                raise AssertionError("Date validation failed")
            except urllib.error.HTTPError as error:
                assert error.code == 400
            try:
                request(base, "/reports", {**report, "location": "C3 - 1st floor"})
                raise AssertionError("Unknown campus area accepted")
            except urllib.error.HTTPError as error:
                assert error.code == 400
            try:
                request(base, "/reports", {**report, "location": "OTHER", "otherLocation": ""})
                raise AssertionError("Blank other campus area accepted")
            except urllib.error.HTTPError as error:
                assert error.code == 400
            url, page = request(base, "/reports", {
                **report, "type": "L", "location": "OTHER", "otherLocation": "Library",
                "locationDetail": "Front desk",
            })
            assert url.endswith("/report/L102?created=1") and "Library - Front desk" in page
        finally:
            stop_server(process)

        assert (directory / "lost_data.txt").exists()
        assert (directory / "found_data.txt").exists()
        process = start_server(executable, directory, port)
        try:
            assert "F101" in request(base, "/")[1]
            csrf = re.search(r"name='csrf' value='([^']+)'", request(base, "/new")[1]).group(1)
            url, page = request(base, "/report/F101/status", dict(csrf=csrf, status="RETURNED"))
            assert url.endswith("/report/F101?updated=1") and "Returned" in page
            assert "No candidates reached" in request(base, "/report/L101")[1]
            url, _ = request(base, "/report/F101/delete", dict(csrf=csrf))
            assert url.endswith("/?deleted=F101")
            assert "F101" not in (directory / "found_data.txt").read_text()
        finally:
            stop_server(process)
    print("Web flow passed: create, match, search, status, delete, reload, validation, CSRF")


if __name__ == "__main__":
    main()
