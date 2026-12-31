# DTLS extension references

The [earlier INET extension inventory](https://github.com/mgonzalezlopezudc/inet/blob/708ffad7a9da963f59573756835d37c6623890dd/doc/project/evidence/standard/rfc9147/extensions.md)
used the identifiers below across several specifications. Follow the
section links for each mechanism and the [protocol profile](../../../protocol/dtls/extensions.md)
for the scope of the simulation. The [RFC 9147 register entries](catalog.md)
cover a separate selection. In particular, keep the original RFC 8446
observations separate from the RFC 9846 update.

| Identifier | Subject | References in the earlier assessment |
| --- | --- | --- |
| <a name="dtls-ext-exchange"></a>DTLS-EXT-EXCHANGE | Post-handshake message ordering | [RFC 9147 §5.8.4](https://www.rfc-editor.org/rfc/rfc9147.html#section-5.8.4) |
| <a name="dtls-ext-ticket"></a>DTLS-EXT-TICKET | Resumption tickets | [RFC 8446 §4.6.1](https://www.rfc-editor.org/rfc/rfc8446.html#section-4.6.1), [RFC 9846 §4.7.1](https://datatracker.ietf.org/doc/html/rfc9846#section-4.7.1) |
| <a name="dtls-ext-early"></a>DTLS-EXT-EARLY | Early data parameters | [RFC 8446 §4.2.10](https://www.rfc-editor.org/rfc/rfc8446.html#section-4.2.10), [RFC 9147 §§5.6, 6.1](https://www.rfc-editor.org/rfc/rfc9147.html#section-5.6) |
| <a name="dtls-ext-admission"></a>DTLS-EXT-ADMISSION | Replay admission | [RFC 8446 §8](https://www.rfc-editor.org/rfc/rfc8446.html#section-8) |
| <a name="dtls-ext-profile"></a>DTLS-EXT-PROFILE | Algorithm selection | [RFC 9846 §§4.3.3, 4.3.7–4.3.9, 5.5](https://datatracker.ietf.org/doc/html/rfc9846) |
| <a name="dtls-ext-cid"></a>DTLS-EXT-CID | Connection identifier negotiation | [RFC 9147 §9](https://www.rfc-editor.org/rfc/rfc9147.html#section-9), [RFC 9146 §3](https://www.rfc-editor.org/rfc/rfc9146.html#section-3) |
| <a name="dtls-ext-cid-request"></a>DTLS-EXT-CID-REQUEST | Requesting a new identifier | [RFC 9147 §§5.8.4, 9](https://www.rfc-editor.org/rfc/rfc9147.html#section-9) |
| <a name="dtls-ext-path"></a>DTLS-EXT-PATH | Peer address changes | [RFC 9146 §6](https://www.rfc-editor.org/rfc/rfc9146.html#section-6), [RFC 9853](https://www.rfc-editor.org/rfc/rfc9853.html) |
| <a name="dtls-ext-heartbeat"></a>DTLS-EXT-HEARTBEAT | Heartbeat permissions | [RFC 6520 §§2–4](https://www.rfc-editor.org/rfc/rfc6520.html#section-2) |
| <a name="dtls-ext-pha"></a>DTLS-EXT-PHA | Post-handshake client authentication | [RFC 9846 §§4.3.6, 4.4.2, 4.7.2](https://datatracker.ietf.org/doc/html/rfc9846#section-4.7.2) |
| <a name="dtls-ext-pmtu"></a>DTLS-EXT-PMTU | Path MTU discovery | [RFC 8899 §§4–6](https://www.rfc-editor.org/rfc/rfc8899.html#section-4) |
| <a name="dtls-ext-version"></a>DTLS-EXT-VERSION | Version selection | [RFC 9147 §§5.3–5.4](https://www.rfc-editor.org/rfc/rfc9147.html#section-5.3) |
| <a name="dtls-ext-12-record"></a>DTLS-EXT-12-RECORD | DTLS 1.2 record layout | [RFC 6347 §4.1](https://www.rfc-editor.org/rfc/rfc6347.html#section-4.1), [RFC 5487 §2](https://www.rfc-editor.org/rfc/rfc5487.html#section-2), [RFC 5289 §3.2](https://www.rfc-editor.org/rfc/rfc5289.html#section-3.2) |
| <a name="dtls-ext-12-recovery"></a>DTLS-EXT-12-RECOVERY | DTLS 1.2 flight recovery | [RFC 6347 §4.2.4](https://www.rfc-editor.org/rfc/rfc6347.html#section-4.2.4) |
| <a name="dtls-ext-12-session"></a>DTLS-EXT-12-SESSION | DTLS 1.2 resumption | [RFC 5077 §3](https://www.rfc-editor.org/rfc/rfc5077.html#section-3), [RFC 5246 §7.3](https://www.rfc-editor.org/rfc/rfc5246.html#section-7.3) |
| <a name="dtls-ext-12-path"></a>DTLS-EXT-12-PATH | DTLS 1.2 connection identifiers | [RFC 9146 §§3–6](https://www.rfc-editor.org/rfc/rfc9146.html#section-3) |
