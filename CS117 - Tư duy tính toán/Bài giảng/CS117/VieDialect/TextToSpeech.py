import requests
import os
import re
import unicodedata
import httpx
import time
from dotenv import load_dotenv

#pip install httpx python-dotenv requests


def download_audio_with_retry(url: str, max_retries: int = 3, delay_seconds: float = 1.5) -> bytes: # tránh tình trạng mạng lag download audio k đc
    for attempt in range(1, max_retries + 1):
        try:
            with httpx.Client(timeout=10) as client:
                response = client.get(url)
            if response.status_code == 200 and response.content:
                return response.content
            elif response.status_code == 404:
                print(f"Attempt {attempt}: 404 Not Found, retrying after {delay_seconds}s...")
            else:
                print(f"Attempt {attempt}: HTTP {response.status_code}, retrying after {delay_seconds}s...")
        except Exception as e:
            print(f"Attempt {attempt}: Lỗi tải file âm thanh: {e}, retrying after {delay_seconds}s...")
        time.sleep(delay_seconds)
    raise Exception(f"Không thể tải file âm thanh sau {max_retries} lần thử.")

def zalo_tts(text: str) -> bytes:
    api_key = os.getenv("ZALO_API_KEY")
    if not api_key:
        raise ValueError("Thiếu ZALO_API_KEY trong file .env")

    url = "https://api.zalo.ai/v1/tts/synthesize" # URL của API TTS Zalo

    headers = {
        "apikey": api_key,
        "Content-Type": "application/x-www-form-urlencoded"
    }

    data = {
        "input": text,
        "speaker_id": "2",
        "speed": "1.0"
    }

    response = httpx.post(url, headers=headers, data=data)
    if response.status_code != 200:
        raise Exception(f"TTS API trả lỗi: {response.text}")

    result = response.json()
    if result.get("error_code") != 0:
        raise Exception(f"TTS API trả lỗi: {result}")

    audio_url = result["data"]["url"]
    audio_content = download_audio_with_retry(audio_url)

    return audio_content

if __name__ == "__main__":
    load_dotenv()
    input_text = "Giờ thì còn điều gì ngoài trừ ngàn nhung nhớ .Người thì về bỏ lại bầu trời nhìn xác xơ.Cả cuộc đời này còn nhỏ dại và giấc mơ. Mà em đâu có hay, đâu biết chăng nơi này."
    try:
        audio_data = zalo_tts(input_text)
        with open("output.mp3", "wb") as f:
            f.write(audio_data)
        print("Tạo file audio thành công: output.mp3")
    except Exception as e:
        print(f"Lỗi: {e}")
