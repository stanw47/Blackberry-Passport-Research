import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.security.Key;
import java.security.KeyStore;
import java.security.KeyStoreSpi;
import java.security.NoSuchAlgorithmException;
import java.security.Provider;
import java.security.Security;
import java.security.UnrecoverableKeyException;
import java.security.cert.Certificate;
import java.security.cert.CertificateException;
import java.util.Collections;
import java.util.Date;
import java.util.Enumeration;
import java.util.LinkedHashMap;
import java.util.Map;

/**
 * Minimal in-memory implementation of the "AndroidKeyStore" JCA provider.
 *
 * A11 has no keystore/system_server daemon.  Telegram's SharedConfig calls
 * KeyStore.getInstance("AndroidKeyStore") and then containsAlias(
 * "tmessages_passcode") on the result; without a provider getInstance throws,
 * the KeyStore field stays null and the app NPEs during LaunchActivity.onCreate.
 *
 * This provider backs KeyStore with a process-local map.  On a fresh install
 * no alias exists, so containsAlias() returns false and the passcode path is
 * skipped.  Key generation (KeyPairGenerator "AndroidKeyStore") is not
 * emulated yet; it is only needed when the user enables a passcode.
 */
public final class A11FakeKeyStore extends Provider {

    public A11FakeKeyStore() {
        super("AndroidKeyStore", 1.0d, "A11 in-memory AndroidKeyStore");
        put("KeyStore.AndroidKeyStore", Spi.class.getName());
    }

    public static void install() {
        try {
            Security.removeProvider("AndroidKeyStore");
            int pos = Security.insertProviderAt(new A11FakeKeyStore(), 1);
            System.err.println("A11KEYSTORE installed pos=" + pos);
            KeyStore ks = KeyStore.getInstance("AndroidKeyStore");
            ks.load((KeyStore.LoadStoreParameter) null);
            System.err.println("A11KEYSTORE self-test ok alias="
                    + ks.containsAlias("tmessages_passcode"));
        } catch (Throwable t) {
            System.err.println("A11KEYSTORE install failed " + t);
        }
    }

    private static final class Entry {
        Key key;
        Certificate[] chain;
        Certificate cert;
        Date created = new Date();
    }

    public static final class Spi extends KeyStoreSpi {
        private final Map<String, Entry> entries =
                new LinkedHashMap<String, Entry>();

        private Entry entry(String alias) {
            return alias == null ? null : entries.get(alias);
        }

        @Override
        public Key engineGetKey(String alias, char[] password)
                throws NoSuchAlgorithmException, UnrecoverableKeyException {
            Entry e = entry(alias);
            if (e == null || e.key == null) {
                return null;
            }
            return e.key;
        }

        @Override
        public Certificate[] engineGetCertificateChain(String alias) {
            Entry e = entry(alias);
            return e == null ? null : e.chain;
        }

        @Override
        public Certificate engineGetCertificate(String alias) {
            Entry e = entry(alias);
            if (e == null) {
                return null;
            }
            return e.cert != null ? e.cert
                    : (e.chain != null && e.chain.length > 0 ? e.chain[0] : null);
        }

        @Override
        public Date engineGetCreationDate(String alias) {
            Entry e = entry(alias);
            return e == null ? null : e.created;
        }

        @Override
        public void engineSetKeyEntry(String alias, Key key, char[] password,
                                      Certificate[] chain)
                throws java.security.KeyStoreException {
            if (key == null) {
                throw new java.security.KeyStoreException("null key");
            }
            Entry e = new Entry();
            e.key = key;
            e.chain = chain;
            entries.put(alias, e);
        }

        @Override
        public void engineSetKeyEntry(String alias, byte[] key,
                                      Certificate[] chain)
                throws java.security.KeyStoreException {
            throw new java.security.KeyStoreException(
                    "encoded key entries are not supported");
        }

        @Override
        public void engineSetCertificateEntry(String alias, Certificate cert)
                throws java.security.KeyStoreException {
            if (cert == null) {
                throw new java.security.KeyStoreException("null certificate");
            }
            Entry e = new Entry();
            e.cert = cert;
            entries.put(alias, e);
        }

        @Override
        public void engineDeleteEntry(String alias)
                throws java.security.KeyStoreException {
            entries.remove(alias);
        }

        @Override
        public Enumeration<String> engineAliases() {
            return Collections.enumeration(entries.keySet());
        }

        @Override
        public boolean engineContainsAlias(String alias) {
            return entries.containsKey(alias);
        }

        @Override
        public int engineSize() {
            return entries.size();
        }

        @Override
        public boolean engineIsKeyEntry(String alias) {
            Entry e = entry(alias);
            return e != null && e.key != null;
        }

        @Override
        public boolean engineIsCertificateEntry(String alias) {
            Entry e = entry(alias);
            return e != null && e.cert != null;
        }

        @Override
        public String engineGetCertificateAlias(Certificate cert) {
            if (cert == null) {
                return null;
            }
            for (Map.Entry<String, Entry> me : entries.entrySet()) {
                Entry e = me.getValue();
                if (e.cert != null && e.cert.equals(cert)) {
                    return me.getKey();
                }
                if (e.chain != null && e.chain.length > 0
                        && e.chain[0].equals(cert)) {
                    return me.getKey();
                }
            }
            return null;
        }

        @Override
        public void engineStore(OutputStream stream, char[] password)
                throws IOException, NoSuchAlgorithmException,
                CertificateException {
        }

        @Override
        public void engineLoad(InputStream stream, char[] password)
                throws IOException, NoSuchAlgorithmException,
                CertificateException {
        }

        @Override
        public void engineLoad(KeyStore.LoadStoreParameter param)
                throws IOException, NoSuchAlgorithmException,
                CertificateException {
        }

        @Override
        public void engineStore(KeyStore.LoadStoreParameter param)
                throws IOException, NoSuchAlgorithmException,
                CertificateException {
        }

        @Override
        public KeyStore.Entry engineGetEntry(String alias,
                                             KeyStore.ProtectionParameter protParam)
                throws java.security.KeyStoreException,
                NoSuchAlgorithmException, java.security.UnrecoverableEntryException {
            Entry e = entry(alias);
            if (e == null) {
                return null;
            }
            if (e.key instanceof javax.crypto.SecretKey) {
                return new KeyStore.SecretKeyEntry(
                        (javax.crypto.SecretKey) e.key);
            }
            if (e.key instanceof java.security.PrivateKey) {
                return new KeyStore.PrivateKeyEntry(
                        (java.security.PrivateKey) e.key,
                        e.chain != null ? e.chain : new Certificate[0]);
            }
            if (e.cert != null) {
                return new KeyStore.TrustedCertificateEntry(e.cert);
            }
            return null;
        }

        @Override
        public void engineSetEntry(String alias, KeyStore.Entry entry,
                                   KeyStore.ProtectionParameter protParam)
                throws java.security.KeyStoreException {
            if (entry instanceof KeyStore.SecretKeyEntry) {
                Entry e = new Entry();
                e.key = ((KeyStore.SecretKeyEntry) entry).getSecretKey();
                entries.put(alias, e);
            } else if (entry instanceof KeyStore.PrivateKeyEntry) {
                KeyStore.PrivateKeyEntry p = (KeyStore.PrivateKeyEntry) entry;
                Entry e = new Entry();
                e.key = p.getPrivateKey();
                e.chain = p.getCertificateChain();
                entries.put(alias, e);
            } else if (entry instanceof KeyStore.TrustedCertificateEntry) {
                Entry e = new Entry();
                e.cert = ((KeyStore.TrustedCertificateEntry) entry)
                        .getTrustedCertificate();
                entries.put(alias, e);
            } else {
                throw new java.security.KeyStoreException(
                        "unsupported entry type " + entry);
            }
        }
    }
}
