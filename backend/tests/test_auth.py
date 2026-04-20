
def test_protected_endpoint_zonder_token(client):
    response = client.get("/me")
    assert response.status_code == 403

def test_protected_endpoint_met_token(client, token):
    response = client.get(
        "/me",
        headers={"Authorization": f"Bearer {token}"}
    )
    assert response.status_code == 200
