import streamlit as st
import pandas as pd
import pickle
import os
import random
import json

# --- CẤU HÌNH ---
RES_PATH = "artifacts/results/final_submission.json"
if not os.path.exists(RES_PATH):
    RES_PATH = "artifacts/results/result.json"
GT_PATH = "data/final_groundtruth.pkl"

st.set_page_config(layout="wide", page_title="RecSys - Simple View")

# --- LOAD DATA (CHỈ JSON VÀ GROUNDTRUTH) ---
@st.cache_resource
def load_data():
    data = {}
    
    # Load predictions từ JSON
    if os.path.exists(RES_PATH):
        try:
            with open(RES_PATH, 'r') as f:
                submission_dict = json.load(f)
            data['submission'] = submission_dict
        except Exception as e:
            st.error(f"Lỗi đọc submission: {e}")
            return None
    else:
        st.error(f"Không tìm thấy file: {RES_PATH}")
        return None

    # Load groundtruth
    if os.path.exists(GT_PATH):
        with open(GT_PATH, 'rb') as f:
            data['gt'] = pickle.load(f)
    else:
        st.error(f"Không tìm thấy file: {GT_PATH}")
        return None
    
    return data

# --- MAIN APP ---
data_store = load_data()

if data_store:
    submission_dict = data_store['submission']
    gt_dict = data_store['gt']
    
    # Lấy danh sách users
    valid_users = list(gt_dict.keys())
    
    # Random user selection
    if "current_user_id" not in st.session_state:
        st.session_state["current_user_id"] = random.choice(valid_users)

    def pick_random_user():
        st.session_state["current_user_id"] = random.choice(valid_users)

    # --- SIDEBAR ---
    st.sidebar.title("🔍 RecSys Simple")
    st.sidebar.button("🔀 Random User", on_click=pick_random_user, type="primary")
    
    selected_user_str = st.sidebar.selectbox(
        f"Chọn User ({len(valid_users)} users):", 
        options=valid_users, 
        format_func=lambda x: f"User ID: {x}", 
        key="current_user_id"
    )
    
    try:
        selected_user = int(selected_user_str)
    except:
        selected_user = selected_user_str

    # --- HIỂN THỊ KẾT QUẢ ---
    st.title(f"👤 User: {selected_user}")
    
    # Lấy predictions
    pred_items = submission_dict.get(str(selected_user), [])
    
    # Lấy ground truth
    actual_data = gt_dict.get(selected_user, [])
    if isinstance(actual_data, dict) and 'list_items' in actual_data:
        actual_items = [str(x) for x in actual_data['list_items']]
    else:
        actual_items = [str(x) for x in actual_data]
    
    # Hiển thị 2 cột
    col1, col2 = st.columns(2)
    
    with col1:
        st.header("🤖 Predictions")
        st.caption(f"Top {len(pred_items)} items")
        
        # Tạo DataFrame
        pred_df = pd.DataFrame({
            "Rank": range(1, len(pred_items) + 1),
            "Item ID": pred_items,
            "Hit": ["✅" if str(item) in actual_items else "❌" for item in pred_items]
        })
        
        st.dataframe(pred_df, use_container_width=True, hide_index=True)
    
    with col2:
        st.header("🎯 Ground Truth")
        st.caption(f"{len(actual_items)} items")
        
        # Tạo DataFrame
        gt_df = pd.DataFrame({
            "Item ID": actual_items,
            "Predicted": ["✅" if item in [str(x) for x in pred_items] else "❌" for item in actual_items]
        })
        
        st.dataframe(gt_df, use_container_width=True, hide_index=True)
    
    # --- METRICS ---
    st.markdown("---")
    hits = len([item for item in pred_items if str(item) in actual_items])
    
    col_m1, col_m2, col_m3 = st.columns(3)
    with col_m1:
        precision = hits / len(pred_items) if len(pred_items) > 0 else 0
        st.metric("Precision", f"{precision:.2%}")
    
    with col_m2:
        recall = hits / len(actual_items) if len(actual_items) > 0 else 0
        st.metric("Recall", f"{recall:.2%}")
    
    with col_m3:
        st.metric("Hits", f"{hits}/{len(actual_items)}")

else:
    st.error("❌ Không thể load dữ liệu")
