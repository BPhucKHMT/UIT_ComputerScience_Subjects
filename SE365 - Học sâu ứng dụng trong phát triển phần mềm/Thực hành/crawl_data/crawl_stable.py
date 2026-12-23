import time
import csv
import os
import re
from datetime import datetime, timedelta
from urllib.parse import urlparse, parse_qs
from selenium import webdriver
from selenium.webdriver.common.by import By
from selenium.webdriver.support.ui import WebDriverWait
from selenium.webdriver.support import expected_conditions as EC
from selenium.webdriver.common.keys import Keys

try:
    import emoji
except ImportError:
    print("Cài đặt thư viện emoji tự động...")
    import subprocess, sys
    subprocess.check_call([sys.executable, "-m", "pip", "install", "emoji"])
    import emoji

# ========== 1. CẤU HÌNH TRÌNH DUYỆT ==========
options = webdriver.ChromeOptions()
options.add_argument("--disable-notifications")
options.add_argument("--start-maximized")

driver = webdriver.Chrome(options=options)
wait = WebDriverWait(driver, 10)
DEBUG_REPLY = True

# ========== 2. HÀM LÀM SẠCH VÀ CHUẨN HOÁ TEXT (TASK 3) ==========
def normalize_text(text):
    if not text:
        return ""
    # Chuyển đổi emoji thành chữ (VD: 🤣 -> :rolling_on_the_floor_laughing:)
    text_demo = emoji.demojize(text, language='en')
    # Loại bỏ khoảng trắng thừa
    text_clean = re.sub(r'\s+', ' ', text_demo).strip()
    return text_clean

def parse_fb_time(time_str):
    time_str = str(time_str).lower().strip()
    now = datetime.now()
    try:
        if "vừa xong" in time_str: return now.strftime("%Y-%m-%d %H:%M")
        if "phút" in time_str:
            m = re.search(r'\d+', time_str)
            if m: return (now - timedelta(minutes=int(m.group()))).strftime("%Y-%m-%d %H:%M")
        if "giờ" in time_str or "h" in time_str:
            m = re.search(r'\d+', time_str)
            if m: return (now - timedelta(hours=int(m.group()))).strftime("%Y-%m-%d %H:%M")
        if "hôm qua" in time_str: return (now - timedelta(days=1)).strftime("%Y-%m-%d")
        if "ngày" in time_str or "d" in time_str:
            m = re.search(r'\d+', time_str)
            if m: return (now - timedelta(days=int(m.group()))).strftime("%Y-%m-%d")
        if "tháng" in time_str:
            parts = time_str.split("tháng")
            day = int(re.search(r'\d+', parts[0]).group())
            month = int(re.search(r'\d+', parts[1]).group())
            year = now.year
            if "202" in time_str:
                year_match = re.search(r'202\d', time_str)
                if year_match: year = int(year_match.group())
            return f"{year}-{month:02d}-{day:02d}"
    except Exception:
        pass
    return time_str

# ========== 3. KHỞI CHẠY BẰNG COOKIES ==========
def login_with_cookie_txt(cookie_file_path):
    print("🚀 Đang truy cập Facebook để tạo môi trường...")
    driver.get("https://www.facebook.com/")
    time.sleep(2)
    print(f"💉 Đang đọc và bơm file {cookie_file_path}...")
    try:
        with open(cookie_file_path, 'r', encoding='utf-8') as file:
            for line in file:
                if not line.strip() or (line.startswith('#') and not line.startswith('#HttpOnly_')): continue
                if line.startswith('#HttpOnly_'): line = line[10:]
                parts = line.strip().split('\t')
                if len(parts) >= 7:
                    cookie = {'domain': parts[0], 'path': parts[2], 'name': parts[5], 'value': parts[6]}
                    try: driver.add_cookie(cookie)
                    except Exception: pass
        driver.refresh()
        wait.until(EC.presence_of_element_located((By.XPATH, "//div[@role='navigation']")))
        print("✅ Đăng nhập THÀNH CÔNG!")
    except Exception as e:
        print(f"❌ Lỗi đăng nhập: {e}")
        driver.quit()
        exit()

# ========== 4. CUỘN VÀ TÌM POSTS (TASK 1: CHỈ LẤY BÀI CỦA FANPAGE) ==========
def scroll_and_collect_posts(fanpage_url, max_scrolls=15):
    print(f"\n🔍 Đang truy cập Fanpage: {fanpage_url}")
    driver.get(fanpage_url)
    time.sleep(5)
    
    collected_posts = []
    seen_post_urls = set() 
    last_height = driver.execute_script("return document.body.scrollHeight")
    scroll_count = 0
    
    # Lấy username fanpage để check link hợp lệ (VD: chephimrevieww)
    fanpage_username = fanpage_url.rstrip('/').split('/')[-1]
    
    while scroll_count < max_scrolls:
        scroll_count += 1
        print(f"⬇️ Đang cuộn lần {scroll_count}/{max_scrolls}...")
        posts = driver.find_elements(By.XPATH, "//div[@role='article']") 
        for post in posts:
            try:
                link_elements = post.find_elements(By.XPATH, ".//a[contains(@href, '/posts/') or contains(@href, '/photos/') or contains(@href, '/videos/')]")
                if not link_elements: continue
                post_url = link_elements[0].get_attribute("href")
                clean_url = post_url.split("?")[0] if post_url else ""
                
                # TASK 1: Filter chặn các bài từ trang khác (Tránh "Gợi ý cho bạn")
                if clean_url in seen_post_urls or not clean_url: continue
                if fanpage_username not in clean_url: continue # Bỏ qua link không chứa username của Fanpage
                
                raw_time = link_elements[0].get_attribute("innerText").strip()
                if not raw_time:
                    spans = post.find_elements(By.XPATH, ".//span[@dir='auto']//span[@aria-label]")
                    for span in spans:
                        label = span.get_attribute("aria-label")
                        if "lúc" in label or "202" in label:
                            raw_time = label
                            break
                            
                post_time = parse_fb_time(raw_time) if raw_time else "Unknown"
                seen_post_urls.add(clean_url)
                post_id = clean_url.rstrip('/').split('/')[-1]
                
                collected_posts.append({
                    "post_id": post_id,
                    "url": clean_url, 
                    "post_time": post_time
                })
                print(f"  👉 Bắt được link bài ID: {post_id}")
            except Exception:
                continue
                
        driver.execute_script("window.scrollTo(0, document.body.scrollHeight);")
        time.sleep(4) 
        new_height = driver.execute_script("return document.body.scrollHeight")
        if new_height == last_height: break
        last_height = new_height
    return collected_posts

# ========== 5. CRAWL CHI TIẾT (TASK 2 - ĐÃ SỬA LUỒNG BẮT FANPAGE REPLY) ==========
def crawl_comments_from_post(post_url, post_id):
    driver.get(post_url)
    time.sleep(3) 

    def _extract_entity_from_href(href):
        if not href:
            return ""
        try:
            parsed = urlparse(href)
            path = (parsed.path or "").strip("/")
            if not path:
                return ""
            if path.lower() == "profile.php":
                profile_id = parse_qs(parsed.query).get("id", [""])[0]
                return f"profile:{profile_id}" if profile_id else ""
            return path.split("/")[0].lower()
        except Exception:
            return ""

    def _extract_author_link_and_entity(block):
        ignored_tokens = [
            "/posts/", "/videos/", "/photos/", "/reel/", "/watch", "/share",
            "/story.php", "/groups/", "/hashtag/", "/events/", "/marketplace/"
        ]
        try:
            anchors = block.find_elements(By.XPATH, ".//a[@href]")
            for a in anchors:
                href = (a.get_attribute("href") or "").strip()
                if not href or "facebook.com" not in href:
                    continue
                href_clean = href.split("?")[0]
                href_lower = href_clean.lower()
                if any(token in href_lower for token in ignored_tokens):
                    continue
                entity = _extract_entity_from_href(href)
                if entity:
                    return href_clean, entity
        except Exception:
            pass
        return "", ""

    page_entity = _extract_entity_from_href(post_url)
    if not page_entity:
        page_entity = _extract_entity_from_href(globals().get("TARGET_FANPAGE", ""))
    
    real_post_content = "Không lấy được nội dung"
    try:
        content_box = driver.find_elements(By.XPATH, "//div[@data-ad-comet-preview='message' or @data-ad-preview='message']")
        if content_box:
            real_post_content = content_box[0].text
        else:
            main_article = driver.find_element(By.XPATH, "(//div[@role='article'])[1]")
            texts = main_article.find_elements(By.XPATH, ".//div[@dir='auto']")
            real_post_content = "\n".join([t.text for t in texts if len(t.text) > 30])
    except Exception:
        pass

    print("  🔄 Đang đào sâu bình luận và phản hồi...")
    comment_area_xpath = "//div[@role='article' and not(ancestor::div[@role='navigation'])]"

    # Bơm JS lướt từ từ (Page down & scroll)
    try:
        body = driver.find_element(By.TAG_NAME, 'body')
        for _ in range(5):
            body.send_keys(Keys.PAGE_DOWN)
            time.sleep(1)
    except Exception:
        body = None

    def _is_expand_button_text(btn_text):
        if not btn_text:
            return False
        cleaned = re.sub(r"\s+", " ", btn_text.lower()).strip()
        forbidden_words = ["chia sẻ", "ẩn", "share", "hide", "đề xuất", "suggested"]
        if any(word in cleaned for word in forbidden_words):
            return False

        patterns = [
            # Vietnamese patterns with numbers
            r"xem tất cả \d+ phản hồi",
            r"xem tất cả \d+ câu trả lời",
            r"xem \d+ phản hồi",
            r"xem thêm \d+ phản hồi",
            # Vietnamese patterns without numbers (classic)
            r"xem thêm .*bình luận",
            r"xem thêm .*phản hồi",
            r"xem phản hồi",
            r"phản hồi trước",
            r"bình luận trước",
            r"đã trả lời", # <-- Đã thêm để bắt nút "Fanpage đã trả lời"
            
            # English patterns
            r"view all \d+ repl(?:y|ies)",
            r"see \d+ repl(?:y|ies)",
            r"view \d+ more repl(?:y|ies)",
            r"view more comments?",
            r"view more repl(?:y|ies)",
            r"view previous repl(?:y|ies)",
            r"has replied", # <-- Đã thêm
            r"replied"      # <-- Đã thêm
        ]
        return any(re.search(p, cleaned) for p in patterns)

    def _expand_all_reply_controls(max_rounds=20, stagnation_limit=3):
        total_clicked = 0
        stagnant_rounds = 0
        rounds_done = 0
        
        def _click_with_fallback(element, btn_text):
            try:
                element.click()
                return True
            except Exception:
                try:
                    driver.execute_script("arguments[0].click();", element)
                    return True
                except Exception:
                    try:
                        parent = driver.execute_script("""
                            let el = arguments[0];
                            while (el && el.tagName !== 'BODY') {
                                if (el.onclick || el.getAttribute('role') === 'button' || el.tagName === 'BUTTON' || el.tagName === 'A') {
                                    return el;
                                }
                                el = el.parentElement;
                            }
                            return arguments[0];
                        """, element)
                        driver.execute_script("arguments[0].click();", parent)
                        return True
                    except Exception:
                        return False

        for round_idx in range(1, max_rounds + 1):
            rounds_done = round_idx
            try:
                articles = driver.find_elements(By.XPATH, comment_area_xpath)
                for art in articles[-4:]:
                    try:
                        driver.execute_script("arguments[0].scrollIntoView({behavior: 'smooth', block: 'center'});", art)
                    except Exception:
                        pass
                time.sleep(0.7)

                before_count = len(driver.find_elements(By.XPATH, comment_area_xpath))
                
                elements = driver.find_elements(
                    By.XPATH,
                    "//div[@role='button' and not(ancestor::div[@role='navigation']) and not(ancestor::div[@role='banner'])]" +
                    " | //button[not(ancestor::div[@role='navigation']) and not(ancestor::div[@role='banner'])]" +
                    " | //a[not(ancestor::div[@role='navigation']) and not(ancestor::div[@role='banner'])]" +
                    " | //span[@role='button' and not(ancestor::div[@role='navigation']) and not(ancestor::div[@role='banner'])]"
                )

                clicked_this_round = 0
                controls_seen = 0
                controls_matched = 0
                sample_texts = []
                
                for elem in elements:
                    try:
                        btn_text = elem.text or ""
                        controls_seen += 1
                        
                        if not _is_expand_button_text(btn_text):
                            if len(sample_texts) < 5:
                                sample_texts.append(f"[no-match] {btn_text[:40]}")
                            continue

                        controls_matched += 1
                        if len(sample_texts) < 5:
                            sample_texts.append(f"[match] {btn_text[:40]}")

                        driver.execute_script("arguments[0].scrollIntoView({behavior: 'smooth', block: 'center'});", elem)
                        time.sleep(0.25)
                        
                        if _click_with_fallback(elem, btn_text):
                            clicked_this_round += 1
                            total_clicked += 1

                        try:
                            wait.until(lambda d: len(d.find_elements(By.XPATH, comment_area_xpath)) > before_count)
                        except Exception:
                            time.sleep(0.8)
                    except Exception:
                        continue

                after_count = len(driver.find_elements(By.XPATH, comment_area_xpath))
                added_blocks = max(0, after_count - before_count)
                if DEBUG_REPLY:
                    print(f"    [expand round {round_idx}] controls_seen={controls_seen}, controls_matched={controls_matched}, clicked={clicked_this_round}, blocks +{added_blocks}, total_blocks={after_count}")

                if clicked_this_round == 0 and body is not None:
                    try:
                        body.send_keys(Keys.PAGE_DOWN)
                        time.sleep(0.6)
                    except Exception:
                        pass

                if clicked_this_round == 0 and added_blocks == 0:
                    stagnant_rounds += 1
                else:
                    stagnant_rounds = 0

                if stagnant_rounds >= stagnation_limit:
                    break
            except Exception:
                break

        return {"total_clicked": total_clicked, "rounds": rounds_done}

    def _clean_author(author_line):
        author = (author_line or "").strip()

        # Đã cập nhật regex để bắt dấu chấm giữa (middle dot), dấu gạch ngang, dấu sao
        author = re.sub(r"\s+(đã trả lời|has replied)(\s*[\·\-\*]\s*\d+\s*(phản hồi|câu trả lời|repl(?:y|ies)))?$", "", author, flags=re.IGNORECASE).strip()
        
        for badge in ["Tác giả", "Top fan", "Author", "Người theo dõi", "Follower"]:
            if author.endswith(f" {badge}"):
                author = author[:-len(badge)-1]
        return author.strip()

    def _is_action_line(line):
        l_lower = (line or "").lower().strip()
        if not l_lower:
            return True

        if re.match(r'^\d+\s*(giờ|phút|giây|ngày|tuần|năm|h|m|s|w|d|y).*', l_lower):
            return True
        if "xem thêm" in l_lower or l_lower.startswith("xem "):
            return True
            
        # Đã cập nhật regex
        if re.match(r"^(đã trả lời)(\s*[\·\-\*]\s*\d+\s*(phản hồi|câu trả lời|replies?))?$", l_lower):
            return True
        if re.match(r"^(has replied)(\s*[\·\-\*]\s*\d+\s*repl(?:y|ies))?$", l_lower):
            return True
        
        action_words = [
            "thích", "like", "phản hồi", "reply", "trả lời",
            "chia sẻ", "share", "top fan", "tác giả"
        ]
        return l_lower in action_words

    def _extract_comment_text(lines):
        content_lines = []
        for line in lines[1:]:
            if _is_action_line(line):
                continue
            content_lines.append(line.strip())

        comment_text = " ".join([x for x in content_lines if x]).strip()
        if comment_text:
            return comment_text

        if len(lines) >= 2:
            fallback = lines[1].strip()
            if fallback and not _is_action_line(fallback):
                return fallback
        return ""

    def _looks_like_comment(lines, aria_lower):
        if len(lines) < 2:
            return False

        first_line = (lines[0] or "").strip()
        
        # Đã cập nhật regex
        first_line_as_author = re.sub(
            r"\s+(đã trả lời|has replied)(\s*[\·\-\*]\s*\d+\s*(phản hồi|câu trả lời|repl(?:y|ies)))?$",
            "",
            first_line,
            flags=re.IGNORECASE,
        ).strip()
        
        if not first_line_as_author or _is_action_line(first_line_as_author):
            return False

        if _extract_comment_text(lines):
            return True

        flat = "\n".join(lines).lower()
        if any(k in flat for k in ["thích", "like", "phản hồi", "reply", "trả lời"]):
            return True
        return any(k in aria_lower for k in ["bình luận", "comment", "phản hồi", "reply", "trả lời"])

    expand_stats = _expand_all_reply_controls(max_rounds=20, stagnation_limit=3)
    print(f"  ℹ️ Expand summary: clicked={expand_stats['total_clicked']}, rounds={expand_stats['rounds']}")
    time.sleep(1)

    raw_blocks = []
    comment_blocks = driver.find_elements(By.XPATH, comment_area_xpath)
    for dom_index, block in enumerate(comment_blocks):
        try:
            raw_text = (block.text or "").strip()
            if not raw_text:
                continue
            lines = [ln.strip() for ln in raw_text.split('\n') if ln.strip()]
            if len(lines) < 2:
                continue

            author_href, author_entity = _extract_author_link_and_entity(block)
            is_page_author = bool(page_entity and author_entity and author_entity == page_entity)

            depth_hint = len(
                block.find_elements(
                    By.XPATH,
                    "./ancestor::div[@role='article' and not(ancestor::div[@role='navigation'])]"
                )
            )
            aria_label_raw = (block.get_attribute("aria-label") or "").strip()
            raw_blocks.append({
                "dom_index": dom_index,
                "text_lines": lines,
                "depth_hint": depth_hint,
                "aria_label_raw": aria_label_raw,
                "aria_label_lower": aria_label_raw.lower(),
                "author_href": author_href,
                "author_entity": author_entity,
                "is_page_author": is_page_author
            })
        except Exception:
            continue

    comments_data = []
    stack = []
    last_root_id = ""
    dropped_count = 0
    parsed_root_count = 0
    parsed_reply_count = 0
    page_reply_detected_count = 0
    page_reply_mapped_parent_ok_count = 0

    for rb in raw_blocks:
        lines = rb["text_lines"]
        aria_lower = rb["aria_label_lower"]
        if not _looks_like_comment(lines, aria_lower):
            dropped_count += 1
            continue

        author = _clean_author(lines[0])
        if not author:
            dropped_count += 1
            continue

        comment_text = _extract_comment_text(lines)
        if not comment_text:
            dropped_count += 1
            continue

        if comment_text.strip() == real_post_content.strip():
            continue

        depth = rb["depth_hint"]
        while stack and stack[-1]["depth"] >= depth:
            stack.pop()

        is_reply = len(stack) > 0
        parent_id_to_save = stack[-1]["comment_id"] if is_reply else ""

        if rb["is_page_author"]:
            page_reply_detected_count += 1

        if not is_reply and any(k in aria_lower for k in ["phản hồi", "reply", "trả lời"]) and last_root_id:
            is_reply = True
            parent_id_to_save = last_root_id

        if not is_reply and rb["is_page_author"] and last_root_id:
            is_reply = True
            parent_id_to_save = last_root_id

        if is_reply and rb["is_page_author"] and parent_id_to_save:
            page_reply_mapped_parent_ok_count += 1

        comment_id = f"{post_id}_cmt_{len(comments_data)}"
        item = {
            "comment_id": comment_id,
            "parent_id": parent_id_to_save,
            "author": author,
            "author_href": rb["author_href"],
            "is_page_author": rb["is_page_author"],
            "comment_raw": comment_text,
            "comment_normalized": normalize_text(comment_text),
            "is_reply": is_reply
        }
        comments_data.append(item)

        if is_reply:
            parsed_reply_count += 1
        else:
            parsed_root_count += 1
            last_root_id = comment_id

        stack.append({"depth": depth, "comment_id": comment_id})

    invalid_reply_without_parent = 0
    for item in comments_data:
        if item["is_reply"] and not item["parent_id"]:
            item["is_reply"] = False
            invalid_reply_without_parent += 1
            parsed_reply_count = max(0, parsed_reply_count - 1)
            parsed_root_count += 1

    print(
        f"  📊 Parse summary: roots={parsed_root_count}, replies={parsed_reply_count}, "
        f"dropped={dropped_count}, fixed_invalid_reply={invalid_reply_without_parent}"
    )
    print(
        f"  📌 Page reply summary: detected={page_reply_detected_count}, "
        f"mapped_parent_ok={page_reply_mapped_parent_ok_count}"
    )
    print(f"  ✅ Gom được {len(comments_data)} bình luận (bao gồm comment + reply).")
    return real_post_content, comments_data

# ========== 6. MAIN GHI FILE (TASK 4) ==========
if __name__ == "__main__":
    COOKIE_FILE = "fb.txt" 
    TARGET_FANPAGE = "https://www.facebook.com/chephimrevieww"
    CSV_FILE = "facebook_comments.csv"
    
    FIELDS = [
        "post_id", "url", "post_content", "post_time", "comment", "parent_id", "author",
        "author_href", "is_page_author", "comment_raw", "comment_normalized", "is_reply"
    ]
    
    login_with_cookie_txt(COOKIE_FILE)
    
    posts = scroll_and_collect_posts(TARGET_FANPAGE, max_scrolls=2) 
    print(f"\n🎯 Đã lấy được link của {len(posts)} bài. Bắt đầu bóc chi tiết!")
    
    file_exists = os.path.exists(CSV_FILE)
    if not file_exists:
        with open(CSV_FILE, mode='w', encoding='utf-8-sig', newline='') as f:
            csv.DictWriter(f, fieldnames=FIELDS).writeheader()
    
    for idx, post in enumerate(posts):
        print(f"\n[{idx+1}/{len(posts)}] Đang xử lý Post ID: {post['post_id']}")
        real_content, comments = crawl_comments_from_post(post['url'], post['post_id'])
        
        with open(CSV_FILE, mode='a', encoding='utf-8-sig', newline='') as f:
            writer = csv.DictWriter(f, fieldnames=FIELDS)
            if not comments:
                writer.writerow({
                    "post_id": post["post_id"], "url": post["url"], "post_time": post["post_time"], "post_content": real_content,
                    "comment": "", "parent_id": "", "author": "", "comment_raw": "[KHÔNG CÓ BÌNH LUẬN]", "comment_normalized": "", "is_reply": ""
                })
            else:
                for cmt in comments:
                    writer.writerow({
                        "post_id": post["post_id"], "url": post["url"], "post_time": post["post_time"], "post_content": real_content,
                        "comment": cmt["comment_id"], "parent_id": cmt["parent_id"], "author": cmt["author"], 
                        "author_href": cmt.get("author_href", ""), "is_page_author": cmt.get("is_page_author", False),
                        "comment_raw": cmt["comment_raw"], "comment_normalized": cmt["comment_normalized"], "is_reply": cmt["is_reply"]
                    })
        time.sleep(3)
    
    print("\n🎉 HOÀN TẤT! File đã được lưu tại:", CSV_FILE)
    driver.quit()