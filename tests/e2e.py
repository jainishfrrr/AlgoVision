"""Browser tests: pip install playwright && playwright install chromium && python3 tests/e2e.py"""
import pathlib
from playwright.sync_api import sync_playwright

URL = (pathlib.Path(__file__).resolve().parent.parent / "index.html").as_uri()
SORTS = ["bubble", "selection", "insertion", "merge", "quick", "heap"]


def text(page, sel):
    return page.inner_text(sel).strip()


def to_end(page):
    page.eval_on_selector("#speed", "e => { e.value = 10; e.dispatchEvent(new Event('input')) }")
    page.click("[data-act=play]")
    page.wait_for_function("document.querySelector('[data-act=play]').textContent.includes('Replay')", timeout=30000)


def apply(page, values, target=None):
    page.fill("#values", values)
    if target is not None:
        page.fill("#target", target)
    page.click("#form button.primary")


def no_overflow(page):
    return page.evaluate("document.documentElement.scrollWidth <= window.innerWidth")


with sync_playwright() as p:
    browser = p.chromium.launch()
    for width, height in [(1280, 850), (768, 1000), (375, 750)]:
        page = browser.new_page(viewport={"width": width, "height": height})
        errors = []
        page.on("pageerror", lambda e: errors.append(str(e)))
        page.on("console", lambda m: m.type == "error" and errors.append(m.text))
        page.goto(URL)
        page.wait_for_selector("h1")
        assert page.locator("#preview i").count() == 18 and no_overflow(page)

        for algo in SORTS:
            page.goto(f"{URL}#/algo/{algo}")
            page.wait_for_selector("#bars i")
            apply(page, "5, -2, 9, 1, 5, 0")
            to_end(page)
            assert page.locator("#bars em").all_text_contents() == ["-2", "0", "1", "5", "5", "9"], algo
            assert page.locator("#bars i.sorted").count() == 6, algo
            assert int(text(page, "#comparisons")) > 0 and no_overflow(page), algo

        # controls
        page.click("[data-act=reset]")
        assert text(page, "#step-count").startswith("Step 0 ")
        page.click("[data-act=next]"); page.click("[data-act=next]"); page.click("[data-act=back]")
        assert text(page, "#step-count").startswith("Step 1 ")
        # slow down, so the run cannot finish before Pause is clicked
        page.eval_on_selector("#speed", "e => { e.value = 4; e.dispatchEvent(new Event('input')) }")
        page.click("[data-act=play]")
        assert "Pause" in text(page, "[data-act=play]")
        page.wait_for_timeout(500)
        page.click("[data-act=play]")
        stopped = text(page, "#step-count")
        assert "Resume" in text(page, "[data-act=play]")
        page.wait_for_timeout(500)
        assert text(page, "#step-count") == stopped

        apply(page, "1, two, 3")
        assert page.is_visible("#error")
        apply(page, "7")
        assert not page.is_visible("#error")

        for algo in ["linear", "binary"]:
            page.goto(f"{URL}#/algo/{algo}")
            page.wait_for_selector("#bars i")
            apply(page, "9 4 7 1", "7")
            to_end(page)
            assert text(page, "#result") == "Index 2", algo
            apply(page, "9 4 7 1", "8")
            to_end(page)
            assert text(page, "#result") == "Not found", algo
            apply(page, "9 4 7 1", "")
            assert page.is_visible("#error")
            apply(page, "", "3")
            assert page.is_visible("#error")

        for algo in ["bfs", "dfs", "dijkstra", "astar"]:
            page.goto(f"{URL}#/algo/{algo}")
            page.wait_for_selector("#grid button")
            page.click("#clear")
            to_end(page)
            assert int(text(page, "#visited")) > 0 and int(text(page, "#length")) > 0, algo
            assert page.locator("#grid .path").count() > 0 and no_overflow(page), algo
            page.click("#maze")
            to_end(page)
            assert text(page, "#length").isdigit(), algo
            # wall in the start node's four neighbours: no path
            cols = page.evaluate("AV.gridState.cols")
            page.click("#clear")
            page.click("[data-tool=wall]")
            start = cols + 1
            for i in [start - cols, start - 1, start + 1, start + cols]:
                page.click(f"#grid [data-i='{i}']")
            to_end(page)
            assert text(page, "#length") == "No path", algo
            page.click("[data-tool=start]")
            page.click("#grid [data-i='0']")
            assert page.inner_text("#grid [data-i='0']") == "S"

        ids = page.evaluate("AV.algorithms.filter(a => a.fields).map(a => a.id)")
        assert len(ids) == 24
        for algo in ids:
            page.goto(f"{URL}#/algo/{algo}")
            page.wait_for_selector("#view td")
            assert not page.is_visible("#error"), algo
            assert text(page, "#answer") == "–", algo
            last = int(text(page, "#step-count").split("/")[1])
            page.click("[data-act=next]")
            page.click("[data-act=back]")
            # jump through the run without waiting for the animation
            page.evaluate("n => { const b = document.querySelector('[data-act=next]'); for (let i = 0; i < n; i++) b.click() }", last)
            assert text(page, "#answer") != "–", algo
            assert page.locator("#view td").count() > 0 and no_overflow(page), algo
            page.fill("input[data-field='0']" if page.locator("input[data-field='0']").count() else "input[data-field='1']", "@@") if page.locator("#form input").count() else None
            if page.locator("#form input").count() and algo != "huffman":
                page.click("#form button")
                assert page.is_visible("#error") and text(page, "#answer") == "–", algo

        page.goto(f"{URL}#/dashboard")
        page.wait_for_selector("#cards a")
        assert text(page, "#n-all") == "36"
        page.fill("#query", "heap")
        assert page.locator("#cards a").count() == 1
        page.fill("#query", "zzz")
        assert page.locator("#cards .empty").count() == 1
        page.fill("#query", "")
        page.click("[data-cat=graph]")
        assert page.locator("#cards a").count() == 4 and no_overflow(page)
        page.click("#theme-btn")
        assert page.get_attribute("html", "data-theme") == "dark"
        page.click("#theme-btn")
        if width < 800:
            page.click("#menu-btn")
            page.click("#nav a[href='#/algo/bfs']")
            page.wait_for_selector("#grid")
        assert not errors, errors
        print(f"{width}px: all checks passed")
        page.close()
    # keyboard, reduced motion and the largest input
    page = browser.new_page(reduced_motion="reduce")
    errors = []
    page.on("pageerror", lambda e: errors.append(str(e)))
    page.goto(URL)
    page.wait_for_selector("#preview i")
    before = page.inner_html("#preview")
    page.wait_for_timeout(2000)
    assert page.inner_html("#preview") == before

    page.goto(f"{URL}#/algo/bubble")
    page.wait_for_selector("#bars i")
    page.keyboard.press("ArrowRight")
    assert text(page, "#step-count").startswith("Step 1 ")
    page.keyboard.press("ArrowLeft")
    assert text(page, "#step-count").startswith("Step 0 ")
    apply(page, ",".join(str(n) for n in range(100, 0, -1)))
    assert page.locator("#bars i").count() == 100
    apply(page, ",".join(["1"] * 101))
    assert "100" in text(page, "#error")

    page.goto(f"{URL}#/algo/bfs")
    page.wait_for_selector("#grid button")
    page.focus("#grid button[tabindex='0']")
    page.keyboard.press("ArrowRight")
    page.keyboard.press("Enter")
    assert "wall" in page.evaluate("document.activeElement.className")
    assert not errors, errors
    print("keyboard, reduced motion and size limits: passed")
    browser.close()
