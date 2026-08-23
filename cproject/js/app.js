document.addEventListener("DOMContentLoaded", function () {

    const loginForm = document.getElementById("loginForm");

    if (loginForm) {

        loginForm.addEventListener("submit", function (event) {

            event.preventDefault();

            const voterID =
                document.getElementById("voterID").value;

            const password =
                document.getElementById("password").value;

            if (voterID.trim() === "" ||
                password.trim() === "") {

                alert("Please enter Voter ID and Password.");

                return;
            }

            alert("Login successful!");

            window.location.href = "candidates.html";
        });
    }


    const registerForm =
        document.getElementById("registerForm");

    if (registerForm) {

        registerForm.addEventListener("submit", function (event) {

            event.preventDefault();

            alert(
                "Registration successful!\n\n" +
                "Your voter account has been created."
            );

            window.location.href = "login.html";
        });
    }

});