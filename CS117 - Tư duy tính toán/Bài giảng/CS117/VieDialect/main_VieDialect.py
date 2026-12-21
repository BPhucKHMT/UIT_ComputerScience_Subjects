from google import genai
from dotenv import load_dotenv
import json
import os
from typing import Optional




class GeminiDialectTranslator:
    def __init__(self, api_key: str, model_name: str = 'gemini-2.5-flash-preview-05-20', dictionary_path: str = None):
        self.client = genai.Client(api_key=api_key)
        self.model_name_display = model_name
        self.model_name = model_name
        self.reference_dictionary = {}
        if dictionary_path:
            self.reference_dictionary = self._load_dialect_dictionary(dictionary_path)

    def _load_dialect_dictionary(self, json_file_path: str) -> dict:
        with open(json_file_path, 'r', encoding='utf-8') as f:
            raw_dictionary = json.load(f)
        processed_dictionary = {}
        for local_word, meanings_list in raw_dictionary.items():
            if isinstance(meanings_list, list) and len(meanings_list) > 0:
                standard_meaning = " / ".join(str(meaning) for meaning in meanings_list)
                if standard_meaning:
                    processed_dictionary[local_word.strip()] = standard_meaning
            elif isinstance(meanings_list, str):
                processed_dictionary[local_word.strip()] = meanings_list.strip()
        return processed_dictionary

    def _create_translation_prompt(self, quang_binh_text: str) -> str:
        prompt = (
            "Bạn là một chuyên gia ngôn ngữ, am hiểu sâu sắc về các phương ngữ tiếng Việt, đặc biệt là tiếng Quảng Bình và tiếng phổ thông chuẩn Hà Nội.\n"
            "Nhiệm vụ của bạn là chuyển đổi đoạn văn bản tiếng Quảng Bình sau đây sang tiếng phổ thông chuẩn Hà Nội.\n"
            "Hãy đảm bảo rằng văn bản đầu ra phải:\n"
            "1. Tự nhiên, mượt mà, dễ hiểu.\n"
            "2. Giữ nguyên ý nghĩa gốc của văn bản đầu vào.\n"
            "3. Sử dụng từ vựng và ngữ pháp chuẩn của tiếng Hà Nội.\n"
            "4. Xử lý các đại từ nhân xưng phù hợp với ngữ cảnh và giọng văn phổ thông.\n"
            "5. CHỈ trả về đoạn văn bản đã được dịch sang tiếng phổ thông chuẩn Hà Nội, không bao gồm bất kỳ lời dẫn, tiêu đề hay giải thích nào khác.\n\n"
        )
        if self.reference_dictionary:
            prompt += "Dưới đây là một số từ địa phương Quảng Bình và nghĩa phổ thông tương đương để bạn tham khảo. Hãy ưu tiên sử dụng các nghĩa này khi gặp các từ đó, nhưng vẫn phải đảm bảo tính tự nhiên và phù hợp với ngữ cảnh của cả câu:\n"
            for tu_qb, nghia_hn in self.reference_dictionary.items():
                prompt += f"- {tu_qb}: {nghia_hn}\n"
            prompt += "\n"
        prompt += (
            "Dưới đây là một vài ví dụ về cách chuyển đổi:\n"
            "Ví dụ 1:\nTiếng Quảng Bình: Mi đi răng mô rứa hè?\nTiếng phổ thông chuẩn Hà Nội: Bạn đi đâu đấy?\n\n"
            "Ví dụ 2:\nTiếng Quảng Bình: Chộ con cá ni to ghê!\nTiếng phổ thông chuẩn Hà Nội: Nhìn thấy con cá này to thật đấy!\n\n"
            "Ví dụ 3:\nTiếng Quảng Bình: Bữa ni tau mệt trong người, khôn mần chi được.\nTiếng phổ thông chuẩn Hà Nội: Hôm nay tôi mệt trong người, không làm gì được.\n\n"
            f"Bây giờ, hãy chuyển đổi đoạn văn bản tiếng Quảng Bình sau đây:\n\"\"\"{quang_binh_text}\"\"\"\n"
            #"Trả về câu định dạng để call api giọng zalo có thể thực hiện text to speech "
        )
        return prompt

    def _call_gemini_api(self, detailed_prompt: str) -> Optional[str]:
        try:
            response = self.client.models.generate_content(
                model=self.model_name,
                contents=[detailed_prompt]
            )
            if not response.candidates:
                return None
            return response.candidates[0].content.parts[0].text.strip()
        except Exception as e:
            print(f"Error calling Gemini API: {e}")
            return None

    def translate(self, input_data: dict) -> dict:
        original_text = input_data.get("text_to_translate")
        detailed_prompt = self._create_translation_prompt(original_text)
        translated_text = self._call_gemini_api(detailed_prompt)
        return {
            "original_text": original_text,
            "translated_text": translated_text,
            "error": None if translated_text else "No translation result"
        }

if __name__ == "__main__":
    load_dotenv()
    api_key_from_env = os.getenv('API_KEY')
    dictionary_file_path = 'dictionary.json'

    translator = GeminiDialectTranslator(
        api_key=api_key_from_env,
        model_name='gemini-2.5-flash-preview-05-20',
        dictionary_path=dictionary_file_path
    )

    test_sentences_qb = [
        "Eng ơi, chộ con cá ni to ghê chưa, tau mới bắt được ở dưới bại đó."
    ]

    results_for_backend = []
    for sentence_qb in test_sentences_qb:
        input_payload = {"text_to_translate": sentence_qb}
        result = translator.translate(input_payload)
        results_for_backend.append(result)
        print(f"Original: {result['original_text']}")
        print(f"Translated: {result['translated_text']}")
        if result['error']:
            print(f"Error: {result['error']}")
        print("-" * 20)

    print("\n--- All results as JSON string for backend ---")
    print(json.dumps(results_for_backend, ensure_ascii=False, indent=2))