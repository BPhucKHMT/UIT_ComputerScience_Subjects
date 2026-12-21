import streamlit as st
import os
from dotenv import load_dotenv
from main_VieDialect import GeminiDialectTranslator
from TextToSpeech import zalo_tts
from TextToSpeech import normalize_text
import tempfile

load_dotenv()
api_key = os.getenv("API_KEY")

translator = GeminiDialectTranslator(
    api_key=api_key,
    dictionary_path="dictionary.json"
)

st.title("Dịch phương ngữ Quảng Bình sang tiếng phổ thông với giọng Zalo")

input_text = st.text_area("Nhập văn bản tiếng Quảng Bình:", height=150)

if st.button("Dịch và phát âm"):
    if not input_text.strip():
        st.warning("Vui lòng nhập văn bản cần dịch.")
    else:
        with st.spinner("Đang xử lý..."):
            result = translator.translate({"text_to_translate": input_text})
            translated = result["translated_text"]
            #translated = normalize_text(translated) if translated else None # chuẩn hóa câu

            if translated:
                st.subheader("Kết quả dịch:")
                st.success(translated)
               
             
