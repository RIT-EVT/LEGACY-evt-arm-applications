
def convert_to_bytes(data):
    """
    Ensure data is of type bytes.
    """
    result = None
    if isinstance(data, bytes):
        result = data
    elif isinstance(data, str):
        result = str.encode(data)
    elif isinstance(data, int):
        stripped_hex_str = hex(data)[2:]
        result = str.encode(stripped_hex_str)

    return result
