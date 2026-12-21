# TextToSpeech_Google.py
from gtts import gTTS
import io

def google_tts(text: str) -> bytes:
    """
    Chuyển văn bản tiếng Việt thành giọng nói sử dụng gTTS (Google Text-to-Speech).

    :param text: Văn bản tiếng Việt cần chuyển sang giọng nói
    :return: Dữ liệu âm thanh dạng bytes (MP3)
    """
    tts = gTTS(text=text, lang='vi')
    mp3_fp = io.BytesIO()
    tts.write_to_fp(mp3_fp)
    mp3_fp.seek(0)
    return mp3_fp.read()
